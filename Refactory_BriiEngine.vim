let SessionLoad = 1
let s:so_save = &g:so | let s:siso_save = &g:siso | setg so=0 siso=0 | setl so=-1 siso=-1
let v:this_session=expand("<sfile>:p")
doautoall SessionLoadPre
silent only
silent tabonly
cd ~/CPP_proyects/Engine_Test
if expand('%') == '' && !&modified && line('$') <= 1 && getline(1) == ''
  let s:wipebuf = bufnr('%')
endif
let s:shortmess_save = &shortmess
set shortmess+=aoO
badd +23 Platform/Private/Platform_Log/Linux/linux_LogCalls.cpp
badd +320 Platform/Private/Thread_OS/Thread_POSIX.cpp
badd +46 Platform/Public/Platform_Brii/Platform_Thread.h
badd +1 Platform/Public/Platform_Brii/Platform_Input.h
badd +86 Platform/Public/Platform_Brii/Platform_FileSystem.h
badd +33 Platform/Public/CoreSystems_Brii/Job_Schedule.h
badd +77 brii_CORE/CMakeLists.txt
badd +37 brii_CORE/Settings/Settings_Time.h
badd +11 brii_CORE/Settings/Settings_JobSystem.h
badd +3 brii_CORE/Settings/Settings_FileSystem.h
badd +37 brii_CORE/Settings/Settings_WindowEngine.h
badd +19 brii_CORE/Settings/Settings_Thread.h
badd +1 brii_CORE/Settings/Settings_UiEngine.h
badd +80 brii_CORE/Application_Engine/Private/Application_PC.cpp
badd +65 brii_CORE/Application_Engine/Public/Application.h
badd +18 brii_CORE/Directories_and_Files/Public/DirAndFiles_info.h
badd +31 brii_CORE/Directories_and_Files/Public/FilesAssets_brii.h
badd +1 brii_CORE/Directories_and_Files/Public/DirAndFile_Manager.h
badd +26 brii_CORE/Settings/Settings_locString.h
badd +11 Platform/Private/CoreSystems_OS/Job_Schedule/Job_Shedule_Linux.cpp
badd +1 Platform/Private/CoreSystems_OS/Job_Schedule/Job_Schedule_generalBrii.cpp
badd +37 Platform/Private/Platform_Log/Linux/linux_Log.cpp
badd +59 Platform/Public/Platform_Brii/Log_System/Platform_Log.h
badd +71 Platform/Public/Platform_Brii/Log_System/Platform_logCalls.h
badd +26 brii_CORE/Settings/Settings_LogEngine.h
badd +3 brii_CORE/Settings/Settings_BriiEngine.h
badd +1 brii_CORE/dataManager/dataTypes_brii.h
badd +1 brii_CORE/dataManager/dataTypes_brii.cpp
badd +31 Platform/Private/FileSystem_OS/Linux/FileSystem_POSIX.cpp
badd +17 brii_CORE/Directories_and_Files/Private/DirAndFile_Manager.cpp
badd +81 brii_CORE/String/BriiType_string.h
badd +70 brii_CORE/String/stringID_brii.h
badd +52 brii_CORE/String/stringID_brii.cpp
badd +892 /usr/include/c++/16/bits/chrono.h
badd +3514 /usr/include/c++/16/type_traits
badd +272 /usr/include/pthread.h
badd +151 brii_CORE/String/BriiType_string.cpp
badd +15 Platform/Public/Platform_Brii/Platform_Types.h
badd +4918 /usr/lib/clang/23/include/emmintrin.h
badd +68 /usr/include/sched.h
badd +21 /usr/include/bits/types/struct_timespec.h
badd +200 /usr/include/bits/types.h
badd +18 learningOpenGL/learningOpenGL.h
badd +61 learningOpenGL/learningOpenGL.cpp
badd +134 Platform/Public/Platform_Brii/Platform_Window.h
badd +166 Platform/Private/Platform_SDL/Public/SDL3_window.cpp
badd +22 Graphics/Public/Graphics_Interface/IGraphics_brii.h
badd +17 Graphics/Private/IG_OpenGL/IGraphics_OpenGL.h
badd +14 Graphics/Private/IG_OpenGL/IGraphics_OpenGL.cpp
badd +7 Graphics/Public/Graphics_Interface/IGraphics_brii.cpp
badd +80 Platform/Private/Platform_SDL/Private/Linux/SDL3_WindowDef_Linux.cpp
badd +1 Platform/Private/Platform_SDL/Public/SDL3_libraries.h
badd +43 brii_CORE/systemManager/logger.h
badd +10 Platform/Public/Platform_Brii/Platform_IOS.h
badd +10 Platform/Public/Platform_Brii/Platform_Engine.h
badd +14 Platform/Private/Platform_SDL/Public/SDL3_WindowDefinitions.h
badd +5 Platform/Private/Platform_SDL/Public/SDL3_WindowDefinitions.cpp
badd +42 Graphics/Private/RHI_Settings_Linux/RHI_Factory_Linux.cpp
badd +20 Graphics/Public/RHI_Settings/RHI_Factory.h
badd +1 Platform/CMakeLists.txt
badd +1 Platform/Private/Platform_SDL/Public/SDL3_Input.cpp
badd +74 brii_CORE/Localization/LocalizationString_brii.h
badd +28 brii_CORE/Localization/Public/SourceLocation_brii.h
badd +1 brii_CORE/Localization/Private/SourceLocation_brii.cpp
badd +111 brii_CORE/Localization/LocalizationString_brii.cpp
badd +1 ~/CPP_proyects/Engine_Test
badd +83 brii_CORE/dataManager/uniquePtr/uniquePtrT_brii.h
badd +1 brii_CORE/dataManager/uniquePtr/uniquePtrT_brii.cpp
badd +84 build/release/_deps/sdl3-src/include/SDL3/SDL_video.h
badd +458 build/release/_deps/sdl3-src/src/dynapi/SDL_dynapi_overrides.h
badd +538 build/release/_deps/sdl3-src/src/dynapi/SDL_dynapi_procs.h
badd +25 brii_CORE/Localization/Public/LocStr_Calls.h
badd +37 brii_CORE/Localization/Private/LocStr_Calls.cpp
badd +114 /usr/include/c++/16/string_view
badd +13 Platform/Private/Platform_Iostream/linux_IOS.cpp
badd +17 learningOpenGL/optimize_Algorithmics/optimizeAlgorithmics.h
badd +1 learningOpenGL/optimize_Algorithmics/optimizeAlgorithmics.cpp
badd +160 build/release/_deps/sdl3-src/include/SDL3/SDL_error.h
badd +2016 learningOpenGL/Render/RenderData.cpp
badd +32 learningOpenGL/Render/Clustered_Shading_Render.cpp
badd +494 build/release/_deps/sdl3-src/include/SDL3/SDL_stdinc.h
badd +1112 /usr/include/c++/16/bits/unique_ptr.h
argglobal
%argdel
$argadd ~/CPP_proyects/Engine_Test
edit Platform/Private/Platform_SDL/Public/SDL3_window.cpp
argglobal
balt Platform/Public/Platform_Brii/Platform_Window.h
setlocal foldmethod=manual
setlocal foldexpr=v:lua.vim.treesitter.foldexpr()
setlocal foldmarker={{{,}}}
setlocal foldignore=#
setlocal foldlevel=99
setlocal foldminlines=1
setlocal foldnestmax=20
setlocal foldenable
silent! normal! zE
sil! 4,7fold
sil! 69,74fold
sil! 57,75fold
sil! 45,76fold
sil! 21,77fold
sil! 19,79fold
sil! 88,92fold
sil! 86,93fold
sil! 84,96fold
sil! 98,101fold
sil! 109,118fold
sil! 128,132fold
sil! 106,141fold
sil! 143,146fold
sil! 148,151fold
sil! 153,157fold
sil! 164,167fold
sil! 174,177fold
sil! 171,178fold
sil! 169,180fold
sil! 183,186fold
sil! 187,190fold
sil! 81,192fold
sil! 197,211fold
let &fdl = &fdl
let s:l = 166 - ((26 * winheight(0) + 24) / 48)
if s:l < 1 | let s:l = 1 | endif
keepjumps exe s:l
normal! zt
keepjumps 166
normal! 03|
lcd ~/CPP_proyects/Engine_Test
tabnext 1
if exists('s:wipebuf') && len(win_findbuf(s:wipebuf)) == 0 && getbufvar(s:wipebuf, '&buftype') isnot# 'terminal'
  silent exe 'bwipe ' . s:wipebuf
endif
unlet! s:wipebuf
set winheight=1 winwidth=20
let &shortmess = s:shortmess_save
let s:sx = expand("<sfile>:p:r")."x.vim"
if filereadable(s:sx)
  exe "source " . fnameescape(s:sx)
endif
let &g:so = s:so_save | let &g:siso = s:siso_save
set hlsearch
nohlsearch
doautoall SessionLoadPost
unlet SessionLoad
" vim: set ft=vim :
