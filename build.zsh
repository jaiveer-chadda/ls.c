#!/usr/bin/env zsh

# build.zsh
# ‾‾‾‾‾‾‾‾‾

# don't try and source this file - it should only be executed directly
if [[ "$ZSH_EVAL_CONTEXT" != 'toplevel' ]] return 1

function -- () {

  setopt local_options warn_create_global warn_nested_var multibyte

  # ————————————————————————————————————————————————————————————————————————— #
  # —— Process CLI Args ————————————————————————————————————————————————————— #

  # dev mode is supposed to be halfway between the debug and production modes
  local mode=dev
  local -a EXTRA_ARGS=()
  local -i 2 print_cmd=0 do_time=0 alloc_dbg=1 run_cmd=1 do_clear=1 do_copy=1
  local -i 10 icons=0

  # I know there's a better way to do this, but this is simple, and it works
  while [[ -n "$1" ]] {
    case "$1" {
      ( --(print-|)cmd   ) print_cmd=1 ;;
      ( --no-clear       ) do_clear=0  ;;
      ( --compile        ) ;&
      ( --no-run         ) run_cmd=0   ;;
      ( --time           ) do_time=1   ;;
      ( --copy           ) do_copy=1   ;;
      ( --no-copy        ) do_copy=0   ;;

      ( --no-alloc-debug | -x ) alloc_dbg=0 ;;
      ( --debug          | -d ) mode=debug  ;;
      ( --prod           | -p ) mode=prod   ;;
      ( --dev            | -v ) mode=dev    ;;

      ( --icons | -i ) {
        if [[ $2 == (-1|<->) ]] { icons=$2 } \
        else { print -ru2 -- "invalid number of icons: \`$2\`"; return 1 }
        shift
      } ;;

      ( --(clang|arg) | -(›|A) ) {
        if [[ $2 == -* ]] { EXTRA_ARGS+="$2" } \
        else { print -ru2 -- "invalid argument: \`$2\`"; return 1 }
        shift
      } ;;

      ( -  ) ;;
      ( -- ) shift ;&
      ( *  ) break ;;
    }
    shift
  }

  # ————————————————————————————————————————————————————————————————————————— #
  # —— Compilation Options —————————————————————————————————————————————————— #

  # equivalent to running `dirname` on this file's path (w/o resolving links)
  local -r _proj_root="${${(%):-%x}:a:h}"

  # save `$PWD` so we can `cd` back to it before running the program
  local -r REAL_PWD="$PWD"
  # we're `cd`ing here to make sure that error messages are printed as
  #  relative (`./source/...`) paths, rather than absolute paths
  cd -q "$_proj_root"

  local -r _source='./source'

  local -r _alloc_debugger="$_source/utils/malloc/malloc.py"

  local -r _temp_dir="$( mktemp -d )"

  local -r _log_file="$_proj_root/logs/allocations.log"
  local -r _log_pipe="$_temp_dir/allocations.fifo"

  local -r CC='clang'  # "$( brew --prefix llvm )/bin/clang"
  local -a CFLAGS=( )
  local -a FEATURES=( )

  # —— Definitions/Undefinitions ——————————————————————— #

  local -a DEFINES=(
    TTYCOLUMNS="$COLUMNS"
    LOG_FILE="\"$_log_file\""
    LOG_PIPE="\"$_log_pipe\""
  )

  local -a UNDEFINE=( )

  # —— Enable & Disable Warnings ——————————————————————— #

  # all `-W...` warnings to enable
  local -a WARNINGS=(
    all      # warn about basic/near-essential code quality & safety issues
    extra    # warn about deeper code issues, which aren't always necessary
    pedantic # warn about the most minute issues like standard compliance, etc.
    vla      # don't allow the use of variable-length arrays
  )

  # all `-W-no-...` warnings to disable
  local -ra NO_WARN=(
    # stops warnings about using `sprintf` instead of the preferred `snprintf`
    deprecated-declarations
    # stops a warning about using a macro that passes 0 inputs to __VA_ARGS__
    #  however, this is needed for the `OPTION_IS()` macro in `options.c`
    variadic-macro-arguments-omitted
  )

  # —— Libraries & Inclusions —————————————————————————— #

  local -ra LDLIBS=( git2 )
  local -ra LIBPATHS=( '/opt/homebrew/opt/libgit2/lib' )
  local -ra INCLUDES=(
    "$_source/"{{utils{/**,},debugging},}
    '/opt/homebrew/opt/libgit2/include'
  )

  local -ra FRAMEWORKS=( CoreFoundation )

  # —— Sanitisation ———————————————————————————————————— #

  local -a SANITISE=(
    address   # throw an error when any memory inconsistencies occur
    integer   # warn during numeric under/overflow, division by 0, etc.
    undefined # raise a warning during undefined behaviour (eg `bool x = 2;`)

    # all undefined behaviour sanitisers not included in `-fsanitise=undefined`
    local-bounds
    implicit-conversion
    float-divide-by-zero
    nullability-{arg,assign,return}
  )

  local -a ASAN_OPTS=(
    print_legend=false
    allocator_may_return_null=false
    detect_stack_use_after_return=true

    stack_trace_format=$'"  %n\t%f   \t%S"'
  )

  if [[ "$( command -v "$CC" )" == *homebrew* ]] ASAN_OPTS+=( detect_leaks=1 )

  # —— Source Files ———————————————————————————————————— #

  # an array of all the program's source files
  local -ra SOURCE_FILES=( "$_source/"**/*.c )

  # —— Execution Options ——————————————————————————————— #

  # location of the outputted binary
  local -r TARGET="$_proj_root/out/lk"
  # where the binary should be copied to
  local -r COPY_TO="$HOME/bin/lk"

  # the command that should be run after compilation
  local -a CMD=( "$TARGET" )

  # ————————————————————————————————————————————————————————————————————————— #
  # —— Option Processing ———————————————————————————————————————————————————— #

  # the `--no-alloc-debug` option implies that you still want `--debug`
  if (( ! alloc_dbg )) mode=debug

  # —— $CFLAGS ————————————————————————————————————————— #

  local optimisation

  case "$mode" {
    ( debug ) optimisation=0; CFLAGS+=( g ) ;;
    ( dev   ) optimisation=1 ;;
    ( prod  ) optimisation=3 ;;
  }

  CFLAGS+=( O$optimisation )

  # —— $CMD ———————————————————————————————————————————— #

  if (( do_clear )) CMD+=( --clear )
  CMD+=( "$@" )

  if (( do_time )) CMD=( zsh -c "time ${(@q)CMD}" )

  # —— $WARNINGS ——————————————————————————————————————— #

  if (( $#NO_WARN )) WARNINGS+=( "no-${(@)^NO_WARN}" )

  # —— $DEFINES ———————————————————————————————————————— #

  # note: `NDEBUG` disables the `assert` macro
  if [[ "$mode" == 'debug' ]] {
    if (( alloc_dbg )) DEFINES+=( DEBUG_ALLOCATIONS )

    DEFINES+=(
      PROJ_ROOT="\"$_proj_root\""
      DEBUG_N_ICONS="$icons"
      DEBUG_MODE
    )
    UNDEFINE+=( NDEBUG )

  } elif [[ "$mode" == 'prod' ]] {
    DEFINES+=( NDEBUG ) UNDEFINE+=( DEBUG_MODE )
  }

  # —— $SANITISE ——————————————————————————————————————— #

  if [[ "$mode" == 'prod' ]] SANITISE=()

  # note: when in debug mode, none of the sanitisers will be running,
  #  so the options defined in `$ASAN_OPTS` won't actually do anything
  local -r ASAN="${(j.:.)ASAN_OPTS}"

  if [[ "$mode" == 'debug' ]] {
    FEATURES+=(
      # in error msgs, strip all path components up to and including `source`
      sanitize-undefined-strip-path-components=$(( ${#_source//[^\/]} + 1 ))
      sanitize-address-use-after-return=runtime
      sanitize-address-use-after-scope

      no-sanitize-merge
      no-omit-frame-pointer
    )
  }

  # ————————————————————————————————————————————————————————————————————————— #
  # —— Collate Build Arguments —————————————————————————————————————————————— #

  # pack the build args into an array, adding each of their relevant prefixes,
  #  and making sure not to add any empty arrays
  local -a BUILD_ARGS

  if (( $#CFLAGS      )) BUILD_ARGS+=(  "-${(@)^CFLAGS}"      )
  if (( $#LDLIBS      )) BUILD_ARGS+=( "-l${(@)^LDLIBS}"      )
  if (( $#DEFINES     )) BUILD_ARGS+=( "-D${(@)^DEFINES}"     )
  if (( $#UNDEFINE    )) BUILD_ARGS+=( "-U${(@)^UNDEFINE}"    )
  if (( $#WARNINGS    )) BUILD_ARGS+=( "-W${(@)^WARNINGS}"    )
  if (( $#INCLUDES    )) BUILD_ARGS+=( "-I${(@)^INCLUDES}"    )
  if (( $#LIBPATHS    )) BUILD_ARGS+=( "-L${(@)^LIBPATHS}"    )
  if (( $#FEATURES    )) BUILD_ARGS+=( "-f${(@)^FEATURES}"    )
  if (( $#FRAMEWORKS  )) BUILD_ARGS+=( "-framework ${(@)^FRAMEWORKS}" )
  if (( $#SANITISE    )) BUILD_ARGS+=( "-fsanitize=${(j:,:)SANITISE}" )

  BUILD_ARGS+=( --output "$TARGET" ) # always add the target file
  BUILD_ARGS+=( "${(@)EXTRA_ARGS}" ) # add any extra user-specified args

  # ————————————————————————————————————————————————————————————————————————— #
  # —— Print Command ———————————————————————————————————————————————————————— #

  if (( print_cmd )) {
    bat -pp -lzsh <<< "${"${:-"$CC $BUILD_ARGS source/**/*.c \\
      && $CMD \\
      && cp $TARGET ~cs/bin/${TARGET##*/}"}"//$_proj_root\//./}"
  }

  # —— Compilation —————————————————————————————————————————————————————————— #

  # source files are added here so they don't mess up the `print_cmd` output
  BUILD_ARGS=( "${(@z)BUILD_ARGS}" -- "${(@)SOURCE_FILES}" )

  echo -n 'compiling...' >&2

  # pass that array of arguments to the compiler
  "$CC" "${(@)BUILD_ARGS}" # compile the program
  local -i 10 retcode=$?

  echo $'\r\e[K' >&2

  if   (( retcode )) return retcode # failed to compile `$CC`
  if ! (( run_cmd )) return 0       # we don't want to run the command

  # —— Run Program ————————————————————————————————————— #

  if [[ "$mode" == 'debug' && "$alloc_dbg" -eq 1 ]] {
    mkfifo "$_log_pipe"
    "$_alloc_debugger" "$_log_pipe" &
    local -ri 10 debugger_pid=$!
  }

  { # then, if successful, execute the program
    #  run the newly compiled binary (with sanitisation options set)
    cd -q "$REAL_PWD"
    ASAN_OPTIONS="$ASAN" "${(@)CMD}"
    retcode=$? # get the return code of `CMD`

  } always { # no matter what happens, make sure to kill the debugger
    if [[ "$mode" == 'debug' && "$alloc_dbg" -eq 1 ]] {
      if (( retcode == 0 )) { =kill -s SIGINFO $debugger_pid; } \
      else                  { =kill -s SIGTERM $debugger_pid; }

      { command rm -f "$_log_pipe"
        command rmdir "$_temp_dir"
      } || echo -E "warning: failed to delete \`$_log_pipe\`" >&2
    }
  }

  # —— Cleanup & Copying ——————————————————————————————— #

  if (( retcode )) return retcode # the function failed

  # if everything compiled, and the function ran without errors,
  #  then copy the binary into `$CS/bin`
  if [[ $mode == 'prod' && $do_copy -ne 0 ]] {
    cp "$TARGET" "$CS/bin/bin/${TARGET##*/}"
  }

  # —— Return ——————————————————————————————————————————————————————————————— #

  return retcode

} "$@"

# ——————————————————————————————————————————————————————————————————————————— #
# ——————————————————————————————————————————————————————————————————————————— #

# spell:ignoreRegExp /(?<!-)[-_]\w+|\w+(?=\|)|asan/gi
