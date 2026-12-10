#pragma once

//Engine Links libraries
#include "Public/Platform_Brii/Platform_Window.h"
#include "SDL3_WindowDefinitions.h"
#include "Public/Platform_Brii/Log_System/Platform_logCalls.h"
#include "Localization/Public/LocStr_Calls.h"
//CPP libraries 
#include <cassert>

///CONTINUE HERE 25/08/2026
///Define a windows manager to save all the posible windows
///Define an enum class to save the type of windows created and save it in the SDL_Window_Context
//FOLLOW THE INSTRUCTIONS IN OBSIDIAN
 


namespace brii
{

 bool init_video()
{
 if(SDL_WasInit(SDL_INIT_VIDEO) == 0)
 {
  if(SDL_Init(SDL_INIT_VIDEO) == false)
  {
   BRII_LOG_ERROR(BF_log::platform_t, BT_String("not init video, SDL_logError = ") + SDL_GetError());
   return false;
  } 
 }

 return true;
}

struct WindowHandle
{
 SDL_Window* Window {nullptr};
};

 Window::Window(){};
 Window::~Window(){ destroy(); };
 
 bool Window::create_Window(const WindowSettings& Window_Settings)
 {     
 
  if(Window_Settings.window_Flags && BF_WindowSet::window_OpenGL_F)
 {
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

  SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
  SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
  SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8); 
 }


  const char* nameWindow { (Window_Settings.windowName_ID != 0) ? brii::get_str(Window_Settings.windowName_ID) : brii::get_str() };

  SDL_Window* windowSDL = SDL_CreateWindow(nameWindow,
                                            Window_Settings.width_size,
                                            Window_Settings.height_size, 
                                            SDL_WindowDef::map_WindowFlags(Window_Settings.window_Flags));

  if(windowSDL == nullptr)
  {
   BRII_LOG_ERROR(BF_log::platform_t, BT_String("not created the windows, SDL_logError = ") + SDL_GetError());
   return false;
  } 

  SDL_SetWindowAlwaysOnTop(windowSDL, Window_Settings.setWindowsInTop);
  SDL_SetWindowPosition(windowSDL, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);

 Window_Context = new WindowHandle{ windowSDL };
 windows_ID = static_cast<BT_WindowID>(SDL_GetWindowID(windowSDL)); 
}

 void* Window::get_WindowHandle()  
 {
   if(exists())
  {
   return static_cast<void*>(Window_Context->Window);
  }

  return nullptr;
 }

 const BT_WindowID* Window::get_WindowID() 
 {
  return &windows_ID;
 }

  bool Window::exists()
 {
   if(Window_Context != nullptr)
  {
   if(Window_Context->Window != nullptr)
   {
    return true;
   }
  }

  return false;
 }

void Window::destroy()
 {  
  SDL_DestroyWindow(Window_Context->Window);
  SDL_Quit();
 }

 WindowManager::~WindowManager(){};

///MODIFY THIS FUNCTION IN THE FUTURE
 bool WindowManager::create_WindowContext(const WindowSettings& Window_Settings)
{
 ///CONTINUE HERE, create the context window to put in the creation of the main window in Application.cpp 
 // size_t size_wc {windows_container.size()};
  //windows_container.resize(size_wc + 1);
 size_t pos {static_cast<size_t>(Window_Settings.window_T) - 1};

 if(pos == -1)
 {
  return false;
 }
 
 return windows_container[pos].create_Window(Window_Settings);
}

 bool WindowManager::contains_window(BT_WindowID window_ID)
{
 for(auto windowFind : windows_container)
 {
  const BT_WindowID* window_get {windowFind.get_WindowID()};
  if(*window_get == window_ID)
  {
   return true;
  }
 }
 return false; 
}

 void WindowManager::destroy_windows()
 {
   for(auto& wd : windows_container)
  {
   WindowHandle* wh {static_cast<WindowHandle*>(wd.get_WindowHandle())};

   if(wh != nullptr)
   {
     if(wh->Window != nullptr)
    {
     SDL_DestroyWindow(wh->Window);
    }
   }
  } 

  
  SDL_Quit(); 
 }

 Window* WindowManager::get_Window(BF_WindowSet::windowType window_ID) 
 {
  if(window_ID == BF_WindowSet::empty_WindowT)
  { 
   return nullptr;
  }
 
  Window* w_out{ &windows_container[static_cast<size_t>(window_ID)] }; 
 
   if(w_out->exists()) //is empty the window
  {
   return nullptr;
  }

  return w_out;
 }
 const Window* WindowManager::get_ConstWindowContext(BT_WindowID window_ID) const
 {

 }

}



///CHANGE THIS BRII PLATFORM | SUBSITUTE FOR BRII PLATFORM MANAGER 
/*
brii_Platform_Window::brii_Platform_Window(){};
brii_Platform_Window::~brii_Platform_Window(){};
void brii_Platform_Window::Initialize(void* API_settings)
{
 sets_GraphicsEngine::Graphics_Settings* SDL_SettingsGraphics {static_cast<sets_GraphicsEngine::Graphics_Settings*>(API_settings)};  
 
 window_SDL3.createWindow(SDL_SettingsGraphics); 
}

void* brii_Platform_Window::get_HandleWindow()
{
 return static_cast<void*>(window_SDL3.get_SDLWindow());
}
*/


