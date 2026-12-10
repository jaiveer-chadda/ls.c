/// @file icons/definitions.h

#ifndef DEFINITIONS_H_
#define DEFINITIONS_H_

/* —— Errors ——————————————————————————————————————————————————————————————————————————————————————————————————————— */

/** The icon displayed when the value of an icon is `NO_ICON`/`((icon_t)L'\0')`. */
#define IC_ERROR					L''
#define IC_ELOOP					L''
#define IC_DIR_ERROR				L'󱧸' // 󱧸 / 󱧹

/* —— Generic —————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_FILE						L'' //  / 󰈤
#define IC_FILE_UNKNOWN				L'󰡯' // 󰡯 / 󱀶

#define IC_FOLDER					L'󰉋' // 󰉋 / 󰉖
#define IC_FOLDER_OPEN				L'󰝰' // 󰝰 / 󰷏

/* —— File Types ——————————————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_FIFO						L'󰢪' // 󰢪		   or   󰤼  󰟥  󰞘  ⇌  ⇆  ⇉  ↔
#define IC_CHRDEV					L'󰥛' //		  or 󰬊  󰈍  
#define IC_BLKDEV					L'' //			 or 󰬉      
#define IC_SYMLINK					L'󰪹' // 󰪹 / 󱀱	or 󱚂  󱪓      󱅷
#define IC_SYMLINK_DIR				L'󰉒' // 󰉒 / 󱉆	or 󱧮  󱧯    
#define IC_SOCKET					L'󱇰' //		  or 󱇰  󰟨
#define IC_WHITEOUT					L'󰟢' //		  or 󰉘  󰮘
#define IC_MOUNT_POINT				L'󱋤' //		  or 󰉉  󱇰  󱊞  󱛟    󰡰

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— Languages ———————————————————————————————————————————————————————————————————————————————————————————————————— */

// note: the definition of `language` here is _very_ loose

#define IC_LANG_GENERIC				L''
#define IC_LANG_SCRIPT				L'󰯁'

#define IC_LANG_ARDUINO				L''
#define IC_LANG_ASCPT				L'󰯂' // or 󰯁 󰯂 󰑷 󰯃
#define IC_LANG_ASP					L''
#define IC_LANG_ASSEMBLY			L''
#define IC_LANG_BASH				L''
#define IC_LANG_C					L''
#define IC_LANG_C_HEADER			L''
#define IC_LANG_CLOJURE				L''
#define IC_LANG_CLOJURE_ALT			L''
#define IC_LANG_CPP					L''
#define IC_LANG_CRYSTAL				L''
#define IC_LANG_CSHARP				L'󰌛'
#define IC_LANG_CSS3				L'󰌜'
#define IC_LANG_D					L''
#define IC_LANG_DART				L''
#define IC_LANG_EDITORCONFIG		L''
#define IC_LANG_ELIXIR				L''
#define IC_LANG_ELM					L''
#define IC_LANG_ERLANG				L''
#define IC_LANG_FENNEL				L''
#define IC_LANG_FORTRAN				L'󱈚'
#define IC_LANG_FSHARP				L''
#define IC_LANG_GCODE				L'󰫴' // lang used to ctrl ctc machines & 3d printers
#define IC_LANG_GLEAM				L'󰦥'
#define IC_LANG_GO					L'' // or    󰟓 
#define IC_LANG_GROOVY				L''
#define IC_LANG_HAML				L''
#define IC_LANG_HASKELL				L''
#define IC_LANG_HDL					L'󰍛'
#define IC_LANG_HOLYC				L'󰂢'
#define IC_LANG_HTML5				L''
#define IC_LANG_JAVA				L''
#define IC_LANG_JSON				L'' // or 󰘦   
#define IC_LANG_JSON_ALT			L'󰘦'
#define IC_LANG_JULIA				L''
#define IC_LANG_JUPYTER				L''
#define IC_LANG_KOTLIN				L''
#define IC_LANG_LESS				L'' // or 
#define IC_LANG_LISP				L'󰅲'
#define IC_LANG_LUA					L''
#define IC_LANG_MARKDOWN			L''
#define IC_LANG_NIM					L''
#define IC_LANG_OCAML				L''
#define IC_LANG_PERL				L''
#define IC_LANG_PHP					L''
#define IC_LANG_PHP_TWIG			L''
#define IC_LANG_POWERSHELL			L''
#define IC_LANG_PURESCRIPT			L''
#define IC_LANG_PYTHON				L''
#define IC_LANG_PYTHON_ALT			L''
#define IC_LANG_R					L''
#define IC_LANG_RBRAILS				L'' // or 󰫏
#define IC_LANG_REGEX				L'󰑑'
#define IC_LANG_RUBY				L'󰴭' // or       󰴭   // also 
#define IC_LANG_RUBY_ALT			L''
#define IC_LANG_RUST				L''
#define IC_LANG_SASS				L''
#define IC_LANG_SCALA				L''
#define IC_LANG_SCHEME				L''
#define IC_LANG_SHELL				L''
#define IC_LANG_STYLUS				L''
#define IC_LANG_SVG					L'󰜡'
#define IC_LANG_SWIFT				L''
#define IC_LANG_TCL					L'󰛓'
#define IC_LANG_TEX					L''
#define IC_LANG_TOML				L''
#define IC_LANG_TSCPT				L'' // or  󰛦 
#define IC_LANG_TYPST				L'' // an alternative to latex
#define IC_LANG_V					L''
#define IC_LANG_VALA				L''
#define IC_LANG_XAML				L'󰙳'
#define IC_LANG_XML					L'󰗀'
#define IC_LANG_YAML				L''
#define IC_LANG_ZIG					L''
#define IC_LANG_ZSH					L''
#define IC_LANG_ZSH_ALT				L''

// note: most of these are js frameworks
#define IC_LANG_JSCPT				L'' // or    󰌞  
#define IC_LANG_JS_BUN				L''
#define IC_LANG_JS_EJS				L'' // lang to generate HTML using JS
#define IC_LANG_JS_GRUNT			L'' // or     // js task runner
#define IC_LANG_JS_GULP				L''
#define IC_LANG_JS_NODE				L''
#define IC_LANG_JS_PUPPETEER		L''
#define IC_LANG_JS_REACT			L''
#define IC_LANG_JS_VUE				L'󰡄'
#define IC_LANG_JS_VUE_NUXT			L'󱄆'
#define IC_LANG_JS_WEBPACK			L'󰜫'

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— Abstract Representations ————————————————————————————————————————————————————————————————————————————————————— */

#define IC_AGENT					L''
#define IC_CHART_TREE				L'󰺔'
#define IC_COPY						L'󰆏'
#define IC_DASHBOARD_EDIT			L'󱥈'
#define IC_DEVELOPER_BOARD			L'󰚗'
#define IC_GRAPH					L'󱁉'
#define IC_ICONS					L''
#define IC_PLAY_LIGHTBULB			L''
#define IC_UI						L''
#define IC_VECTOR_CURVE				L'󰕙'
#define IC_VECTOR_POINT				L'󰕟'
#define IC_WEB_GLOBE				L'󰖟'

/* —— Alpha-Based Icons ———————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_CODESPELL				L'󰓆'
#define IC_FONT						L''
#define IC_FUNCTIONS				L'󰡱'
#define IC_HEX						L'󱊧'
#define IC_INFO						L''
#define IC_JV						L'↧'
#define IC_LAMBDA					L'󰘧'
#define IC_TRANSLATION				L'󰗊'
#define IC_VAR						L'󰫧'

/* —— Apple ———————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_APPLE					L'' // also 󰀵 󰘳 󰀶 󰀹 󰀷 󰲄 󰀸
#define IC_APPLE_ALT				L'󰀹' // also 󰀵 󰘳 󰀶 󰀹 󰀷 󰲄 󰀸
#define IC_APPLE_APP				L''
#define IC_APPLE_APPS				L''
#define IC_APPLE_CMD				L'󰘳'
#define IC_APPLE_NO_ICLOUD			L'󰅤'

/* —— Build Systems ———————————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_CMAKE					L''
#define IC_EBUILD					L'' // https://wiki.gentoo.org/wiki/Ebuild
#define IC_GRADLE					L'' // build system
#define IC_MAKEFILE					L'' // build system
#define IC_NINJA					L'󰝴' // build system

/* —— Computer-Based Representations ——————————————————————————————————————————————————————————————————————————————— */

#define IC_NETWORK					L'󰲝' // 󰛳 / 󰲝
#define IC_SERVER_PROCESS			L'' //			[cod-server_process]
#define IC_SHARE					L'' //			[cod-share] // or 󱒃    󱇴 󱆭  󰒗 󱔔  
#define IC_SUBTITLE					L'󰨖' // 󰨖 / 󰨗
#define IC_TERM_UNIX				L'󰆍'
#define IC_TERM_WINDOWS				L'' //			[cod-terminal_cmd]
#define IC_TEXT_BOX					L'󰈚' // 󰈚 / 󰧭
#define IC_TIMELINE					L'󰯑' // 󰯑 / 󰯒
#define IC_TIMELINE_CLOCK			L'󱇻' // 󱇻 / 󱇼

/* —— Database Tools ——————————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_RDB						L'' // database engine
#define IC_SQLITE					L'' // database engine

/* —— Files ———————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_FILE_BACKUP				L'󰤘' // 󰤘 / 󰕁
#define IC_FILE_BINARY				L'' //			 [oct-file_binary]
#define IC_FILE_CAD					L'󰻫' // 󰻫
#define IC_FILE_COMMA				L'󰈘' // 󰈘 / 󰺥
#define IC_FILE_COMPRESSED			L'' //			 [oct-file_zip]
#define IC_FILE_CONFIG				L'󱁻' // 󱁻 / 󱁼
#define IC_FILE_HIDDEN				L'󰘓' // 󰘓
#define IC_FILE_IMAGE				L'󰈟' // 󰈟 / 󰺰
#define IC_FILE_LO_CALC				L'' // 		 [linux-libreofficecalc]
#define IC_FILE_LO_DRAW				L'' // 		 [linux-libreofficedraw]
#define IC_FILE_LO_IMPRESS			L'' // 		 [linux-libreofficeimpress]
#define IC_FILE_LO_MATHS			L'' // 		 [linux-libreofficemath]
#define IC_FILE_LO_WRITER			L'' // 		 [linux-libreofficewriter]
#define IC_FILE_LOCK				L'󰈡' // 󰈡 / 󱀰
#define IC_FILE_MINUS				L'󱪛' // 󱪛 / 󱪜
#define IC_FILE_MS_EXCEL			L'󰈛' // 󰈛 / 󱀭
#define IC_FILE_MS_PPTX				L'󰈧' // 󰈧 / 󱀵
#define IC_FILE_MS_WORD				L'󰈬' // 󰈬 / 󱀾
#define IC_FILE_MULTIPLE			L'󰈢' // 󰈢 / 󱀲
#define IC_FILE_MUSIC				L'󰈣' // 󰈣 / 󰸪
#define IC_FILE_PDF					L'' // 		 [fa-file_pdf]
#define IC_FILE_PLUS				L'󱪝' // 󱪝 / 󱪞
#define IC_FILE_SIGNED				L'󱧃' // 󱧃		   // or 󱇧 / 󱇨
#define IC_FILE_TEXT				L'󰈙' // 󰈙 / 󰧮
#define IC_FILE_URL					L'󱅷' // 󱅷 / 󱅸

/* —— Folders —————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_DIR_BACKUP				L'󰝉' // 󰝉 / 󰕂
#define IC_DIR_BUILD				L'󱧼' // 󱧼 / 󱧽
#define IC_DIR_CONFIG				L'󱁿' // 󱁿 / 󱂀
#define IC_DIR_DOCUMENT				L'󰲂' // 󰲂 / 󰲃
#define IC_DIR_DOWNLOAD				L'󰉍' // 󰉍 / 󱃩
#define IC_DIR_FILE					L'󱧶' // 󱧶 / 󱧷
#define IC_DIR_GIT					L'' // 		 [custom-folder_git]
#define IC_DIR_GITHUB				L'' // 		 [custom-folder_github]
#define IC_DIR_HASH					L'󰴉' // 󰴉 / 󰴊
#define IC_DIR_HIDDEN				L'󱞞' // 󱞞
#define IC_DIR_HOME					L'󱂵' // 󱂵 / 󱂶
#define IC_DIR_INFO					L'󱂷' // 󱂷 / 󱂸
#define IC_DIR_KEY					L'󰢬' // 󰢬 / 󱃬
#define IC_DIR_LEFT_RIGHT			L'󱧬' // 󱧬 / 󱧭
#define IC_DIR_MARKER				L'󱉭' // 󱉭 / 󱉮
#define IC_DIR_MULT					L'󰉓' // 󰉓 / 󰉕
#define IC_DIR_MUSIC				L'󱍙' // 󱍙 / 󱍚
#define IC_DIR_NPM					L'' // 		 [custom-folder_npm]
#define IC_DIR_OBJECTS				L'󱋣' // 󱋣 / 󱋤
#define IC_DIR_OUTLINE_OFF			L'󱧹' // 󱧸 / 󱧹
#define IC_DIR_PENCIL				L'󰣞' // 󰣞 / 󰷎
#define IC_DIR_PICTURES				L'󰉏' // 󰉏		   // also 󰥶
#define IC_DIR_QUESTION				L'󱧋' // 󱧊 / 󱧋
#define IC_DIR_SHARE				L'󱧳' // 󱧰 / 󱧳	// or 󱧰 󱧳 󱆭
#define IC_DIR_STAR					L'󰚝' // 󰚝 / 󰮟
#define IC_DIR_STAR_MULT			L'󱏓' // 󱏓 / 󱏔
#define IC_DIR_TEMP					L'󰪺' // 󰪺 / 󰪻
#define IC_DIR_TREE					L'󰙅' // 󰙅 / 󱏒
#define IC_DIR_USER					L'󰉌' // 󰉌 / 󰮜

/* —— Gaming / Social —————————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_DISCORD					L''
#define IC_GODOT					L''
#define IC_SPOTIFY					L''
#define IC_STEAM					L''
#define IC_SWITCH					L'󰟡'
#define IC_UNITY					L''
#define IC_VIMEO					L''

/* —— Humans / Animals / Humanoid —————————————————————————————————————————————————————————————————————————————————— */

#define IC_PERSON					L''
#define IC_PEOPLE					L''
#define IC_HANDSHAKE_HEART			L'' // code of conduct

#define IC_BUG						L''
#define IC_COW						L'󰆚'
#define IC_COW_ALT					L''
#define IC_DRAGON					L''
#define IC_FISH						L''

#define IC_GHOST					L'󱙝'
#define IC_ROBOT					L'󰚩'

/* —— Lists ———————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_LIST_ALPHABETICAL		L'󰈍'
#define IC_LIST_BULLETED			L'󰉹'
#define IC_LIST_CHECKED				L''
#define IC_LIST_ICONS				L'󰉺'
#define IC_LIST_NUMBERED			L'󰉻'

/* —— Locks & Keys ————————————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_KEY						L'󰌆' // private key
#define IC_KEY_OUTLINE				L'󰷖' // public key
#define IC_KEY_OUTLINE_DIAGONAL		L''
#define IC_LOCK						L''
#define IC_LOCK_CIRCLE				L''

/* —— Logos ———————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_CUDA						L''
#define IC_DROPBOX					L''
#define IC_ESLINT					L'' // code analysis tool for js
#define IC_FONTFORGE				L''
#define IC_GFORM					L'' // wordpress ai form builder
#define IC_GOOGLE_CLOUD				L'󱇶'
#define IC_GRAPHQL					L'' // api manager
#define IC_HEROKU					L'' // cloud platform server
#define IC_JENKINS					L'' // automation server
#define IC_NORG						L'' // ai commerce platform
#define IC_PRETTIER					L''
#define IC_PUPPET					L'' // config management tool
#define IC_RSS						L''
#define IC_SSH						L'󰣀'
#define IC_STACK_EXCHANGE			L''
#define IC_TERRAFORM				L'󱁢'
#define IC_THUNDERBIRD				L'' // email client
#define IC_VAGRANT					L'' // or 
#define IC_XORG						L''

/* —— Media Players ———————————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_MPV						L'' // cli media player
#define IC_VLC						L'󰕼'

/* —— Musical —————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_MIDI						L'󰣲' // or 󰣲 󰣱
#define IC_MUSIC_QUAVERS			L''
#define IC_MUSIC_STYLE				L'󰽻'
#define IC_PLAYLIST					L'󰲹'
#define IC_SQ_WAVE					L'󱑻'
#define IC_TREB_CLEF				L'󰽰'

/* —— Numerical ———————————————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_N1						L'󱁒' // 󱁒
#define IC_00						L'󰬹' // 󰬹 󰲞 󰎡 󰼎 󰲟 󰎣 󰎢
#define IC_01						L'󰬺' // 󰬺 󰲠 󰎤 󰼏 󰲡 󰎦 󰎥
#define IC_02						L'󰬻' // 󰬻 󰲢 󰎧 󰼐 󰲣 󰎩 󰎨
#define IC_03						L'󰬼' // 󰬼 󰲤 󰎪 󰼑 󰲥 󰎬 󰎫
#define IC_04						L'󰬽' // 󰬽 󰲦 󰎭 󰼒 󰲧 󰎮 󰎲
#define IC_05						L'󰬾' // 󰬾 󰲨 󰎱 󰼓 󰲩 󰎰 󰎯
#define IC_06						L'󰬿' // 󰬿 󰲪 󰎳 󰼔 󰲫 󰎵 󰎴
#define IC_07						L'󰭀' // 󰭀 󰲬 󰎶 󰼕 󰲭 󰎸 󰎷
#define IC_08						L'󰭁' // 󰭁 󰲮 󰎹 󰼖 󰲯 󰎻 󰎺
#define IC_09						L'󰭂' // 󰭂 󰲰 󰎼 󰼗 󰲱 󰎾 󰎽
#define IC_9P						L'󰿮' // 󰿮 󰲲 󰎿 󰼘 󰲳 󰏁 󰏀
#define IC_10						L'󰿩' // 󰿩 󰿬 󰽽 󰿪 󰿭 󰽾 󰿫

/* —— Operating Systems / Distros —————————————————————————————————————————————————————————————————————————————————— */

#define IC_OS_ANDROID				L''
#define IC_OS_ARCH					L''
#define IC_OS_DEBIAN				L''
#define IC_OS_KDE					L''
#define IC_OS_LINUX					L''
#define IC_OS_MSDOS					L''
#define IC_OS_NIXOS					L''
#define IC_OS_WAYLAND				L''
#define IC_OS_WINDOWS				L''

/* —— Package/Version/Environment Managers ————————————————————————————————————————————————————————————————————————— */

#define IC_CONDA					L''
#define IC_DOCKER					L''
#define IC_GIT						L'󰊢'
#define IC_GIT_HEAD					L''
#define IC_GITLAB					L''
#define IC_HOMEBREW					L'󱄖'
#define IC_NPM						L''
#define IC_PLATFORMIO				L''
#define IC_RPM						L''
#define IC_SVN						L''
#define IC_YARN						L''

/* —— Photo/Video/3D Editors ——————————————————————————————————————————————————————————————————————————————————————— */

#define IC_BLENDER					L'󰂫'
#define IC_DRAWIO					L''
#define IC_FREECAD					L''
#define IC_GIMP						L''
#define IC_ILLUSTRATOR				L''
#define IC_KDENLIVE					L'' // video editor
#define IC_KICAD					L'' // pcb / cad software
#define IC_KRITA					L'' // painting program
#define IC_PHOTOSHOP				L''
#define IC_PRUSASLICER				L'' // 3d printing software
#define IC_SCAD						L'' // cad modeller

/* —— Physical Devices / Media / Components ———————————————————————————————————————————————————————————————————————— */

#define IC_3D_PRINTER				L'󰐫'
#define IC_CACHE					L''
#define IC_CHIP						L''
#define IC_CIRCUIT_BOARD			L''
#define IC_DATA_MATRIX				L'󱔼'
#define IC_DATABASE					L''
#define IC_DEVICES					L'󰾰'
#define IC_DISC						L''
#define IC_DISC_PLAYER				L'󰥠'
#define IC_FLOPPY_DISC				L'󰉉' // or 󰆓
#define IC_GBA						L'󱎓'
#define IC_KEYBOARD					L''
#define IC_LAPTOP					L''
#define IC_MONITOR					L''
#define IC_MONITOR_CONTENT			L'󰨇'
#define IC_MONITOR_SCREENSHOT		L'󰹑'
#define IC_MONITOR_SMALL			L'󱡶'
#define IC_PROJECTOR				L'󱠏'
#define IC_RASPBERRY_PI				L'' // or    󰐿
#define IC_REMOTES					L'󰌘'
#define IC_RESISTOR_NODES			L'󰭅'
#define IC_SLIDERS					L''
#define IC_SYSTEM					L'󰡀'
#define IC_VHS						L'󰨛'
#define IC_VIDEOS					L''

/* —— Physical Objects ————————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_ARCHIVE_BOX_CLOCK		L'󱝏'
#define IC_BANK						L''
#define IC_BANK_CHECK				L'󱙕'
#define IC_BAT						L'󰡓'
#define IC_BOOK						L'󰂺'
#define IC_BOOK_OPEN				L''
#define IC_BOOK_SEARCH				L'󰺄'
#define IC_BOOKMARK					L'󰃀'
#define IC_BUILDING					L'󱔟'
#define IC_BULLSEYE_ARROW			L'󰣉'
#define IC_CALENDAR					L''
#define IC_CALENDAR_CLOCK			L'󰃰'
#define IC_CAMERA					L'󰄀'
#define IC_CLOCK					L''
#define IC_COFFEE					L''
#define IC_CORN_COB					L'󰞸' // i.e. ksh - the korn shell
#define IC_CROWN					L''
#define IC_DUMPSTER					L''
#define IC_DUSTBIN					L''
#define IC_EARTH_BOX_AMERICAS		L'󰛍'
#define IC_EARTH_GLOBE_EUROPE		L''
#define IC_EARTH_GLOBE_SE_ASIA		L''
#define IC_EMAIL					L''
#define IC_GEAR_COG					L''
#define IC_GRAD_CAP					L''
#define IC_HAMMER					L'󰣪'
#define IC_HOOK						L'󰛢'
#define IC_LASER					L'󱒄'
#define IC_LICENSE					L''
#define IC_LINK						L'󰌹'
#define IC_MAGNET					L''
#define IC_MAIL						L'󰇰'
#define IC_MAP_LEGEND				L'󰨁'
#define IC_MOUSE					L'󰍽'
#define IC_MOUSTACHE				L''
#define IC_MOVIES					L'󰿎'
#define IC_NEWSPAPER				L''
#define IC_NOTEBOOK					L''
#define IC_PACKAGE					L'' // or  󰏖  󰏓
#define IC_PAINT_ROLLER				L''
#define IC_PALETTE					L'󰏘'
#define IC_PENCIL_BOX				L''
#define IC_PIPE						L'󰟥'
#define IC_PIPE_BROKEN				L'󰟦'
#define IC_PRINTER					L'󰐪'
#define IC_RACING_HELMET			L'󰶓'
#define IC_ROSE						L'󰧲'
#define IC_SHIP						L''
#define IC_TAG_MULTIPLE				L'󰓻'
#define IC_TEARDROP					L''
#define IC_TEST_TUBE				L'󰙨'
#define IC_TOOLS					L'󱁤'
#define IC_WRENCH					L''

/* —— Punctuation —————————————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_AT_SIGN					L''
#define IC_BRACES_DOT				L''
#define IC_PLUS_MINUS				L''
#define IC_QUESTION_CIRCLE			L''
#define IC_SHEBANG					L'󱆃'

/* —— Shapes & Arrows —————————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_2X2_SQUARES				L''
#define IC_CIRCLE					L'󰝦'
#define IC_DIAMOND					L''
#define IC_DOWNLOAD					L'󰇚'
#define IC_EXTRACT					L'󰆸'
#define IC_RIGHT_ARR_TO_BRACK		L'' // also 
#define IC_SQUARE_OUTLINE			L''
#define IC_STAR						L''

/* —— Shields —————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_SHIELD_CHECK				L'󰕥'
#define IC_SHIELD_CHEQUERED			L'󰒃'
#define IC_SHIELD_KEY				L'󰯄'
#define IC_SHIELD_LOCK				L'󰦝'

/* —— Text Editors ————————————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_ATOM						L''
#define IC_EMACS					L''
#define IC_INTELLIJ					L''
#define IC_LABVIEW					L''
#define IC_NANO						L''
#define IC_NEOVIM					L''
#define IC_ORG						L'' // emacs addon
#define IC_SUBLIME					L''
#define IC_VIM						L''
#define IC_VS						L'' // or 󰘐
#define IC_VSCODE					L'󰨞'
#define IC_VSCODIUM					L'' // or 

/* —— UI / GUI Managers ———————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_GTK						L'' // gimp toolkit - gui-maker
#define IC_LXDE						L'' // desktop emulator
#define IC_LXQT						L'' // qt desktop env
#define IC_MAVEN					L'' // gui-maker
#define IC_QT						L''
#define IC_SVELTE					L'' // ui framework

/* —— Window Managers —————————————————————————————————————————————————————————————————————————————————————————————— */

#define IC_BSPWM					L''
#define IC_HYPRLAND					L'' // window manager
#define IC_I3						L'' // window manager
#define IC_JWM						L'' // joe's window manager
#define IC_TMUX						L''

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#endif /* !DEFINITIONS_H_ */

// spell:ignoreRegexp /(?<=\bIC_)\w+|(?<=\{[ \t]+")[\w-.]+(?=")|(?<=\bU+)[A-Z0-9]{4,5}\b/g
