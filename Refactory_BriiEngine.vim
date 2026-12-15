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
badd +71 learningOpenGL/Application_Engine/Public/Application.h
badd +1 ~/CPP_proyects/Engine_Test
badd +131 Graphics/Private/IG_OpenGL/IGraphics_OpenGL.cpp
badd +22 Graphics/Private/IG_OpenGL/IGraphics_OpenGL.h
badd +20 Graphics/Private/RHI_Settings_Linux/RHI_Factory_Linux.cpp
badd +11 Graphics/Public/RHI_Settings/RHI_Factory.h
badd +38 Graphics/Public/Graphics_Interface/IGraphics_Types.h
badd +1 Graphics/Public/Graphics_Interface/IGraphics_CommandList.h
badd +17 Graphics/Public/Graphics_Interface/IGraphics_brii.cpp
badd +23 Graphics/Public/Graphics_Interface/IGraphics_brii.h
badd +25 brii_CORE/Localization/Public/LocStr_Calls.h
badd +38 brii_CORE/Settings/Settings_locString.h
badd +17 brii_CORE/Localization/LocalizationString_brii.cpp
badd +37 brii_CORE/Localization/LocalizationString_brii.h
badd +20 brii_CORE/Localization/Public/SourceLocation_brii.h
badd +1 brii_CORE/Localization/Private/SourceLocation_brii.cpp
badd +1 brii_CORE/Localization/Private/LocStr_Calls.cpp
badd +73 Graphics/CMakeLists.txt
badd +13 Platform/Public/Platform_Brii/Platform_Input.h
badd +7 Platform/Public/Platform_Brii/Platform_Memory.h
badd +9 brii_CORE/Private/MemoryManager.cpp
badd +44 Platform/Public/Platform_Brii/Platform_Thread.h
badd +8 brii_CORE/Public/MemoryManager.h
badd +38 Platform/Public/Platform_Brii/Platform_Window.h
badd +11 Platform/Private/Memory_OS/Linux/Platform_Memory_Linux.cpp
badd +112 learningOpenGL/Application_Engine/Private/Application_PC.cpp
badd +39 brii_CORE/CMakeLists.txt
badd +57 Platform/CMakeLists.txt
badd +16 Platform/Public/Platform_Brii/Platform_FileSystem.h
badd +123 Platform/Private/FileSystem_OS/Linux/FileSystem_POSIX.cpp
badd +208 /usr/include/fcntl.h
badd +1 Platform/Private/FileSystem_OS/Windows/FileSystem_Windows.cpp
badd +1 Platform/Public/Platform_Brii/Platform_Types.h
badd +89 brii_CORE/dataManager/dataTypes_brii.h
badd +69 brii_CORE/Settings/Settings_FileSystem.h
badd +1 Platform/Public/Platform_Brii/Platform_Engine.h
badd +1 Platform/Public/Platform_Brii/Platform_IOS.h
badd +26 /usr/include/bits/struct_stat.h
badd +125 /usr/include/sys/stat.h
argglobal
%argdel
$argadd ~/CPP_proyects/Engine_Test
edit learningOpenGL/Application_Engine/Private/Application_PC.cpp
argglobal
balt learningOpenGL/Application_Engine/Public/Application.h
setlocal foldmethod=manual
setlocal foldexpr=v:lua.vim.treesitter.foldexpr()
setlocal foldmarker={{{,}}}
setlocal foldignore=#
setlocal foldlevel=99
setlocal foldminlines=1
setlocal foldnestmax=20
setlocal foldenable
silent! normal! zE
sil! 3,8fold
sil! 18,21fold
sil! 23,26fold
sil! 28,31fold
sil! 40,47fold
sil! 58,61fold
sil! 68,71fold
sil! 49,86fold
sil! 93,96fold
sil! 99,102fold
sil! 106,110fold
sil! 90,120fold
sil! 122,125fold
sil! 10,127fold
let &fdl = &fdl
let s:l = 110 - ((30 * winheight(0) + 24) / 48)
if s:l < 1 | let s:l = 1 | endif
keepjumps exe s:l
normal! zt
keepjumps 110
normal! 02|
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
