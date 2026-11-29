/// @file icons/definitions.h

#ifndef DEFINITIONS_H_
#define DEFINITIONS_H_

/* —— Errors ——————————————————————————————————————————————————————————————————————————————————————————————————————— */

/** The icon displayed when the value of an icon is `NO_ICON`/`((icon_t)L'\0')`. */
#define IC_ERROR			L''
#define IC_ELOOP			L''
#define IC_DIR_ERROR		L'󱧸'

/* —— Generic —————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_FILE				L' ' // 
#define IC_FILE_UNKNOWN		L' ' // 󰡯

#define IC_FOLDER			L' ' // 󰉋
#define IC_FOLDER_OPEN		L'󰝰' // 󰝰

/* —— File Types ——————————————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_PIPE				L'󰢪' // or   󰤼  󰟥  󰞘  ⇌  ⇆  ⇉  ↔
#define IC_CHRDEV			L'󰥛' // or 󰬊  󰈍  
#define IC_BLKDEV			L'' // or 󰬉      
#define IC_SYMLINK			L'󰪹' // or 󱚂  󱪓      󱅷
#define IC_SYMLINK_DIR		L'󰉒' // or 󱧮  󱧯    
#define IC_SOCKET			L'󱇰' // or 󱇰  󰟨
#define IC_WHITEOUT			L'󰟢' // or 󰉘  󰮘
#define IC_MOUNT_POINT		L'󱋤' // or 󰉉  󱇰  󱊞  󱛟    󰡰

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— Languages ———————————————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_LANG_GENERIC		L''
#define IC_LANG_SCRIPT		L'󰯁'

#define IC_LANG_ARDUINO		L''
#define IC_LANG_ASCPT		L'󰯂' // or 󰯁 󰯂 󰑷 󰯃
#define IC_LANG_ASSEMBLY	L''
#define IC_LANG_BASH		L''
#define IC_LANG_C			L''
#define IC_LANG_C_HEADER	L''
#define IC_LANG_CPP			L''
#define IC_LANG_CSHARP		L'󰌛'
#define IC_LANG_D			L''
#define IC_LANG_ELIXIR		L''
#define IC_LANG_FENNEL		L''
#define IC_LANG_FORTRAN		L'󱈚'
#define IC_LANG_FSHARP		L''
#define IC_LANG_GLEAM		L'󰦥'
#define IC_LANG_GO			L'' // or    󰟓 
#define IC_LANG_GROOVY		L''
#define IC_LANG_HASKELL		L''
#define IC_LANG_HDL			L'󰍛'
#define IC_LANG_HOLYC		L'󰂢'
#define IC_LANG_JAVA		L''
#define IC_LANG_JSCPT		L'' // or    󰌞    // also 
#define IC_LANG_KOTLIN		L''
#define IC_LANG_LUA			L''
#define IC_LANG_NIM			L''
#define IC_LANG_OCAML		L''
#define IC_LANG_PERL		L''
#define IC_LANG_PHP			L''
#define IC_LANG_PYTHON		L''
#define IC_LANG_R			L''
#define IC_LANG_RBRAILS		L'' // or 󰫏
#define IC_LANG_RUBY		L'󰴭' // or       󰴭   // also 
#define IC_LANG_RUBY_ALT	L''
#define IC_LANG_RUST		L''
#define IC_LANG_SASS		L''
#define IC_LANG_SCHEME		L''
#define IC_LANG_SHELL		L''
#define IC_LANG_STYLUS		L''
#define IC_LANG_TEX			L''
#define IC_LANG_TSCPT		L'' // or  󰛦 
#define IC_LANG_V			L''
#define IC_LANG_ZIG			L''
#define IC_LANG_ZSH			L''
#define IC_LANG_ZSH_ALT		L''

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— Universal ———————————————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_N1				L'󱁒' // 󱁒
#define IC_00				L'󰬹' // 󰬹 󰲞 󰎡 󰼎 󰲟 󰎣 󰎢
#define IC_01				L'󰬺' // 󰬺 󰲠 󰎤 󰼏 󰲡 󰎦 󰎥
#define IC_02				L'󰬻' // 󰬻 󰲢 󰎧 󰼐 󰲣 󰎩 󰎨
#define IC_03				L'󰬼' // 󰬼 󰲤 󰎪 󰼑 󰲥 󰎬 󰎫
#define IC_04				L'󰬽' // 󰬽 󰲦 󰎭 󰼒 󰲧 󰎮 󰎲
#define IC_05				L'󰬾' // 󰬾 󰲨 󰎱 󰼓 󰲩 󰎰 󰎯
#define IC_06				L'󰬿' // 󰬿 󰲪 󰎳 󰼔 󰲫 󰎵 󰎴
#define IC_07				L'󰭀' // 󰭀 󰲬 󰎶 󰼕 󰲭 󰎸 󰎷
#define IC_08				L'󰭁' // 󰭁 󰲮 󰎹 󰼖 󰲯 󰎻 󰎺
#define IC_09				L'󰭂' // 󰭂 󰲰 󰎼 󰼗 󰲱 󰎾 󰎽
#define IC_9P				L'󰿮' // 󰿮 󰲲 󰎿 󰼘 󰲳 󰏁 󰏀
#define IC_10				L'󰿩' // 󰿩 󰿬 󰽽 󰿪 󰿭 󰽾 󰿫

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— Dir Names, File Names, & File Extensions ————————————————————————————————————————————————————————————————————— */

#define IC_APPLE			L'' // also 󰀵 󰘳 󰀶 󰀹 󰀷 󰲄 󰀸
#define IC_CONDA			L''
#define IC_GIT				L'󰊢'
#define IC_INTELLIJ			L''
#define IC_LOCK				L''
#define IC_PALETTE			L'󰏘'
#define IC_SHELL			L'󱆃'
#define IC_SHELL_CMD		L'󰆍'
#define IC_VIM				L''

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— Dir Names & File Extensions —————————————————————————————————————————————————————————————————————————————————— */

#define IC_AGENT			L''
#define IC_BINARY			L''
#define IC_CACHE			L''
#define IC_LESS				L'' // or 
#define IC_LIBRARY			L''
#define IC_POWERSHELL		L''
#define IC_RASPBERRY_PI		L'' // or    󰐿
#define IC_REGEX			L'󰑑'
#define IC_SWIFT			L''
#define IC_VIDEOS			L''
#define IC_VSCODE			L'󰨞'

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— File Names & Extensions —————————————————————————————————————————————————————————————————————————————————————— */

#define IC_CMAKE			L''
#define IC_DOCKER			L''
#define IC_EDITORCONFIG		L''
#define IC_EMACS			L''
#define IC_ENV				L''
#define IC_FILE_CONFIG		L'󱁻'
#define IC_FLAKE			L''
#define IC_FONT				L''
#define IC_FREECAD			L''
#define IC_GRADLE			L''
#define IC_IMAGE			L''
#define IC_KDENLIVE			L''
#define IC_KICAD			L''
#define IC_KORN				L'󰞸'
#define IC_KRITA			L''
#define IC_LICENSE			L''
#define IC_LOG				L''
#define IC_MAKE				L''
#define IC_NODEJS			L''
#define IC_QT				L''
#define IC_README			L'󰂺'
#define IC_TMUX				L''
#define IC_TRANSLATION		L'󰗊'

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— Dir Extensions & File Extensions ————————————————————————————————————————————————————————————————————————————— */

#define IC_CLOUD_OFF		L'󰅤'

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— Directory Extensions ————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_APP				L''
#define IC_BACKUP_DIR		L'󰝉'

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— Directory Names —————————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_APPLICATIONS		L''
#define IC_ARCHIVE			L'󱝏'
#define IC_BANK_CHECK		L'󱙕'
#define IC_BAT				L'󰡓'
#define IC_BUILDING			L'󱔟'
#define IC_CAMERA			L'󰄀'
#define IC_CAR				L'󰞬'
#define IC_CHIP				L''
#define IC_CIRCLE			L'󰝦'
#define IC_COMMAND			L'󰘳'
#define IC_CONTACTS			L'󰉌'
#define IC_COPY				L'󰆏'
#define IC_COREDUMP			L''
#define IC_CROWN			L''
#define IC_DEBUG			L''
#define IC_DESKTOP			L''
#define IC_DEVICES			L'󰾰'
#define IC_DIR_MARKER		L'󱉭'
#define IC_DIR_QUESTION		L'󱧋'
#define IC_DIR_SHARE		L'󱧳' // or 󱧰 󱧳 󱆭
#define IC_DIR_STAR_MULT	L'󱏓'
#define IC_DISCORD			L''
#define IC_DOCUMENTS		L'󰲂'
#define IC_DOWNLOADS		L'󰉍'
#define IC_DRAGON			L''
#define IC_EXERCISM			L''
#define IC_FAVORITES		L'󰚝'
#define IC_FILE_TREE		L'󰙅'
#define IC_FISH				L''
#define IC_FOLDER_BUILD		L'󱧼'
#define IC_FOLDER_CONFIG	L''
#define IC_FOLDER_ETC		L'󱧶'
#define IC_FOLDER_GIT		L''
#define IC_FOLDER_GITHUB	L''
#define IC_FOLDER_HIDDEN	L'󱞞'
#define IC_FOLDER_INFO		L'󱂷'
#define IC_FOLDER_KEY		L'󰢬'
#define IC_FOLDER_MULT		L'󰉓'
#define IC_FOLDER_NPM		L''
#define IC_FOLDER_OBJECTS	L'󱋣'
#define IC_FOLDER_REFS		L'󱧬'
#define IC_FONTFORGE		L''
#define IC_FUNCTIONS		L'󰡱'
#define IC_GEAR				L''
#define IC_GEM				L''
#define IC_GHOST			L'󱙝'
#define IC_GRAD_CAP			L''
#define IC_HAMMER			L'󰣪'
#define IC_HASH_DIR			L'󰴉'
#define IC_HOME				L'󱂵'
#define IC_HOOK				L'󰛢'
#define IC_JUPYTER			L''
#define IC_JV				L'↧'
#define IC_KEYBOARD			L''
#define IC_LAPTOP			L''
#define IC_LINEARMOUSE		L'󰍽'
#define IC_LINK				L'󰌹'
#define IC_LIST				L'󰉹'
#define IC_LIST_ICONS		L'󰉺'
#define IC_LIST_NUMBERED	L'󰉻'
#define IC_MAIL				L'󰇰'
#define IC_MAN_PAGES		L'󰺄'
#define IC_MAP_LEGEND		L'󰨁'
#define IC_MOVIES			L'󰿎'
#define IC_MUSIC_DIR		L'󱍙'
#define IC_NEOFETCH			L'󱥈'
#define IC_NEOVIM			L''
#define IC_NOFOLLOW			L''
#define IC_NOTES			L''
#define IC_NVM				L''
#define IC_OPT				L''
#define IC_PICTURES			L'󰉏'
#define IC_PIP				L''
#define IC_PIPES			L'󰟦'
#define IC_PUBLIC			L'󰛍'
#define IC_PUPPETEER		L''
#define IC_RAYCAST			L''
#define IC_REMOTES			L'󰌘'
#define IC_RESOLVE			L'󰕟'
#define IC_RESOURCES		L'󱧶'
#define IC_RGT_TO_BRACK		L'' // also 
#define IC_ROSE				L'󰧲'
#define IC_SHARED			L'' // or 󱒃    󱇴 󱆭  󰒗 󱔔  
#define IC_SHIP				L''
#define IC_SPOTIFY			L''
#define IC_SRC				L'󰣞'
#define IC_SVN				L''
#define IC_SYSTEM			L'󰡀'
#define IC_TAGS				L'󰓻'
#define IC_TEMP				L'󰪺'
#define IC_TERM				L''
#define IC_TEST_DIR			L'󰙨'
#define IC_TIMELINE			L'󰯑'
#define IC_TIMELINE_CLOCK	L'󱇻'
#define IC_TOOLS			L'󱁤'
#define IC_TOP				L'󰨇'
#define IC_TRASH			L''
#define IC_TREE_CHART		L'󰺔'
#define IC_USER				L''
#define IC_USERS			L'󰉌'
#define IC_VAR				L'󰫧'
#define IC_VPN				L'󰲝'
#define IC_VSC_SHARED		L'' // or 
#define IC_WEB				L'󰖟'

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— File Extensions —————————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_ACF				L''
#define IC_AI				L''
#define IC_APPLE_ALT		L'󰀹' // also 󰀵 󰘳 󰀶 󰀹 󰀷 󰲄 󰀸
#define IC_ASP				L''
#define IC_AUDIO			L''
#define IC_AUDIO_FILE		L'󰈣'
#define IC_BACKUP_FILE		L'󰤘'
#define IC_BLEND			L'󰂫'
#define IC_BOOK				L''
#define IC_CAD				L'󰻫'
#define IC_CALENDAR			L''
#define IC_CLOJURE_1		L''
#define IC_CLOJURE_2		L''
#define IC_COFFEE			L''
#define IC_COM				L''
#define IC_COMPRESSED		L''
#define IC_COW				L'󰆚'
#define IC_CR				L''
#define IC_CSS3				L'󰌜'
#define IC_CSV				L''
#define IC_CU				L''
#define IC_DART				L''
#define IC_DATA				L'󱔼'
#define IC_DATABASE			L''
#define IC_DEB				L''
#define IC_DESKTOP_EXT		L''
#define IC_DIFF				L''
#define IC_DISK_IMAGE		L''
#define IC_DOCUMENT			L''
#define IC_DOWNLOAD			L'󰇚'
#define IC_DRAWIO			L''
#define IC_EBUILD			L''
#define IC_EDA_PCB			L''
#define IC_EDA_SCH			L'󰭅'
#define IC_EJS				L''
#define IC_ELM				L''
#define IC_EML				L''
#define IC_ERLANG			L''
#define IC_EXTRACT			L'󰆸'
#define IC_FIFO_EXT			L'󰟥'
#define IC_FILE_3D			L'󰆧'
#define IC_FILE_MULTIPLE	L'󰈢'
#define IC_FILE_TEXT		L''
#define IC_GBA				L'󱎓'
#define IC_GCODE			L'󰫴'
#define IC_GFORM			L''
#define IC_GIMP				L''
#define IC_GIST_SECRET		L''
#define IC_GODOT			L''
#define IC_GRAPH			L'󱁉'
#define IC_GRAPHQL			L''
#define IC_GTK				L''
#define IC_HAML				L''
#define IC_HEX				L'󱊧'
#define IC_HIDDEN_FILE		L'󰘓'
#define IC_HTML5			L''
#define IC_ICNS				L''
#define IC_INFO				L''
#define IC_JL				L''
#define IC_JSON				L'' // or 󰘦   
#define IC_JWMRC			L''
#define IC_KEY				L''
#define IC_KEYPASS			L''
#define IC_KML				L''
#define IC_KMZ				L''
#define IC_LISP				L'󰅲'
#define IC_MAGNET			L''
#define IC_MARKDOWN			L''
#define IC_MID				L'󰣲'
#define IC_MSF				L''
#define IC_MUSIC_STYLE		L'󰽻'
#define IC_MUSTACHE			L''
#define IC_NINJA			L'󰝴'
#define IC_NORG				L''
#define IC_NOTEBOOK			L''
#define IC_ODF				L''
#define IC_ODG				L''
#define IC_ODP				L''
#define IC_ODS				L''
#define IC_ODT				L''
#define IC_OPAM				L'󰘧'
#define IC_ORDER			L'󰈍'
#define IC_ORG				L''
#define IC_OS_ANDROID		L''
#define IC_OS_LINUX			L''
#define IC_OS_WINDOWS		L''
#define IC_OS_WINDOWS_CMD	L''
#define IC_OUT				L''
#define IC_PDF				L''
#define IC_PHOTOSHOP		L''
#define IC_PKG				L'' // or  󰏖  󰏓
#define IC_PLAYLIST			L'󰲹'
#define IC_PP				L''
#define IC_PRINTER			L'󰐪'
#define IC_PUBLIC_KEY		L'󰷖'
#define IC_PURS				L''
#define IC_RAYTRACE			L'󱒄'
#define IC_RAZOR			L''
#define IC_RDB				L''
#define IC_REACT			L''
#define IC_RPM				L''
#define IC_RSS				L''
#define IC_SAVE				L'󰉉' // or 󰆓
#define IC_SCAD				L''
#define IC_SCALA			L''
#define IC_SERVICE			L''
#define IC_SHEET			L''
#define IC_SHIELD_CHECK		L'󰕥'
#define IC_SHIELD_KEY		L'󰯄'
#define IC_SHIELD_LOCK		L'󰦝'
#define IC_SIGNED_FILE		L'󱧃'
#define IC_SLIDE			L''
#define IC_SQ_WAVE			L'󱑻'
#define IC_SQLITE			L''
#define IC_SUBLIME			L''
#define IC_SUBTITLE			L'󰨖'
#define IC_SVELTE			L''
#define IC_SWITCH			L'󰟡'
#define IC_TCL				L'󰛓'
#define IC_TERRAFORM		L'󱁢'
#define IC_TOML				L''
#define IC_TORRENT			L''
#define IC_TREB_CLEF		L'󰽰'
#define IC_TWIG				L''
#define IC_TYPST			L''
#define IC_UI				L''
#define IC_UI_GLADE			L'󰹑'
#define IC_UNITY			L''
#define IC_URL				L'󱅷'
#define IC_VALA				L''
#define IC_VECTOR			L'󰜡'
#define IC_VECTOR_COMP		L'󰕙'
#define IC_VHS				L'󰨛'
#define IC_VI				L''
#define IC_VSIX				L''
#define IC_VUE				L'󰡄'
#define IC_XAML				L'󰙳'
#define IC_XML				L'󰗀'
#define IC_XPI				L''
#define IC_YAML				L''

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— File Names ——————————————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_ARCHBTW			L''
#define IC_ATOM				L''
#define IC_BOOKMARK			L'󰃀'
#define IC_BSPWM			L''
#define IC_BULLSEYE_ARROW	L'󰣉'
#define IC_BUN				L''
#define IC_CALENDAR_CLOCK	L'󰃰'
#define IC_CLOCK			L''
#define IC_CODE_OF_CONDUCT	L''
#define IC_CODESPELL		L'󰓆'
#define IC_COVERAGE			L''
#define IC_DEV_TREE_BLOB	L'󰚗'
#define IC_DROPBOX			L''
#define IC_EARTH			L''
#define IC_ESLINT			L''
#define IC_FILE_MINUS		L'󱪛'
#define IC_FILE_PLUS		L'󱪝'
#define IC_GIT_HEAD			L''
#define IC_GITLAB			L''
#define IC_GOOGLE_CLOUD		L'󱇶'
#define IC_GRUNT			L''
#define IC_GULP				L''
#define IC_HEROKU			L''
#define IC_HOMEBREW			L'󱄖'
#define IC_HOOK				L'󰛢'
#define IC_HYPRLAND			L''
#define IC_I3				L''
#define IC_ICONS			L''
#define IC_INIT_PY			L''
#define IC_JENKINSFILE		L''
#define IC_JSON_ALT			L'󰘦'
#define IC_KDE				L''
#define IC_LXDE				L''
#define IC_LXQT				L''
#define IC_MACOS_ICON_R		L''
#define IC_MPV				L''
#define IC_NANO				L''
#define IC_NEWS				L''
#define IC_NPM				L''
#define IC_NUXT				L'󱄆'
#define IC_PAINTBRUSH		L''
#define IC_PEOPLE			L''
#define IC_PLATFORMIO		L''
#define IC_POM				L''
#define IC_PRETTIER			L''
#define IC_PRIVATE_KEY		L'󰌆'
#define IC_PRUSASLICER		L''
#define IC_RENOVATE			L'󰉼'
#define IC_ROBOT			L'󰚩'
#define IC_SECURITY			L'󰒃'
#define IC_SSH_LOGO			L'󰣀'
#define IC_STAR				L''
#define IC_STOW				L''
#define IC_TEXT_BOX			L'󰈚'
#define IC_TODO				L''
#define IC_VAGRANT			L'⍱'
#define IC_VIMEO			L''
#define IC_VLC				L'󰕼'
#define IC_VOLUME			L'󰥠'
#define IC_WEBPACK			L'󰜫'
#define IC_WESTON			L''
#define IC_WRENCH			L''
#define IC_XORG				L''
#define IC_YARN				L''

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#endif /* !DEFINITIONS_H_ */

// spell:ignoreRegexp /(?<=\bIC_)\w+|(?<=\{[ \t]+")[\w-.]+(?=")|(?<=\bU+)[A-Z0-9]{4,5}\b/g
