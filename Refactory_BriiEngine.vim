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
badd +57 learningOpenGL/Application_Engine/Public/Application.h
badd +1 ~/CPP_proyects/Engine_Test
badd +158 Graphics/Private/IG_OpenGL/IGraphics_OpenGL.cpp
badd +22 Graphics/Private/IG_OpenGL/IGraphics_OpenGL.h
badd +20 Graphics/Private/RHI_Settings_Linux/RHI_Factory_Linux.cpp
badd +19 Graphics/Public/RHI_Settings/RHI_Factory.h
badd +44 Graphics/Public/Graphics_Interface/IGraphics_Types.h
badd +1 Graphics/Public/Graphics_Interface/IGraphics_CommandList.h
badd +17 Graphics/Public/Graphics_Interface/IGraphics_brii.cpp
badd +23 Graphics/Public/Graphics_Interface/IGraphics_brii.h
badd +32 brii_CORE/Localization/Public/LocStr_Calls.h
badd +31 brii_CORE/Settings/Settings_locString.h
badd +17 brii_CORE/Localization/LocalizationString_brii.cpp
badd +37 brii_CORE/Localization/LocalizationString_brii.h
badd +36 brii_CORE/Localization/Public/SourceLocation_brii.h
badd +1 brii_CORE/Localization/Private/SourceLocation_brii.cpp
badd +1 brii_CORE/Localization/Private/LocStr_Calls.cpp
badd +73 Graphics/CMakeLists.txt
badd +13 Platform/Public/Platform_Brii/Platform_Input.h
badd +35 Platform/Public/Platform_Brii/Platform_Memory.h
badd +9 brii_CORE/Private/MemoryManager.cpp
badd +44 Platform/Public/Platform_Brii/Platform_Thread.h
badd +9 brii_CORE/Public/MemoryManager.h
badd +38 Platform/Public/Platform_Brii/Platform_Window.h
badd +127 Platform/Private/Memory_OS/Linux/Platform_Memory_Linux.cpp
badd +110 learningOpenGL/Application_Engine/Private/Application_PC.cpp
badd +39 brii_CORE/CMakeLists.txt
badd +57 Platform/CMakeLists.txt
badd +122 Platform/Public/Platform_Brii/Platform_FileSystem.h
badd +362 Platform/Private/FileSystem_OS/Linux/FileSystem_POSIX.cpp
badd +208 /usr/include/fcntl.h
badd +1 Platform/Private/FileSystem_OS/Windows/FileSystem_Windows.cpp
badd +1 Platform/Public/Platform_Brii/Platform_Types.h
badd +78 brii_CORE/dataManager/dataTypes_brii.h
badd +122 brii_CORE/Settings/Settings_FileSystem.h
badd +1 Platform/Public/Platform_Brii/Platform_Engine.h
badd +1 Platform/Public/Platform_Brii/Platform_IOS.h
badd +26 /usr/include/bits/struct_stat.h
badd +125 /usr/include/sys/stat.h
badd +32 /usr/include/bits/dirent.h
badd +6 brii_CORE/String/stringID_brii.h
argglobal
%argdel
$argadd ~/CPP_proyects/Engine_Test
edit Platform/Private/Memory_OS/Linux/Platform_Memory_Linux.cpp
argglobal
balt Platform/Public/Platform_Brii/Platform_FileSystem.h
setlocal foldmethod=manual
setlocal foldexpr=v:lua.vim.treesitter.foldexpr()
setlocal foldmarker={{{,}}}
setlocal foldignore=#
setlocal foldlevel=99
setlocal foldminlines=1
setlocal foldnestmax=20
setlocal foldenable
silent! normal! zE
sil! 2,4fold
sil! 14,17fold
sil! 12,20fold
sil! 34,37fold
sil! 43,46fold
sil! 56,59fold
sil! 64,67fold
sil! 71,74fold
sil! 81,87fold
sil! 78,90fold
sil! 76,93fold
sil! 100,103fold
sil! 110,113fold
sil! 119,122fold
sil! 50,130fold
sil! 39,134fold
sil! 31,135fold
sil! 22,139fold
sil! 144,148fold
sil! 150,153fold
sil! 170,173fold
sil! 157,175fold
sil! 155,178fold
sil! 180,183fold
sil! 6,185fold
sil! 190,193fold
sil! 195,198fold
sil! 188,199fold
let &fdl = &fdl
let s:l = 117 - ((27 * winheight(0) + 24) / 48)
if s:l < 1 | let s:l = 1 | endif
keepjumps exe s:l
normal! zt
keepjumps 117
normal! 040|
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
