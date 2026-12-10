#pragma once

#include "dataManager/dataTypes_brii.h"
#include "String/stringID_brii.h"
#include "Settings/Settings_WindowEngine.h"

/*
 class Brii_Window
i{
 
 private

 public: 
 
 brii_Platform_Window();
 ~brii_Platform_Window();
 
 void Initialize_GraphicsAPI(void* API_settings);
 //void create_Window( 

 void* get_HandleWindow();

};*/

//this class is defined in SDL3_Window.cpp or other type
namespace WindowDef
{
  bool predifined_ResolutionWindow(int& height, int& width);
}


namespace brii
{
 bool init_video();

 struct WindowHandle;
 
 struct WindowSettings
 {
  BT_StringID windowName_ID{};
//  const char* title_window{nullptr}; 

  BF_WindowSet::windowType window_T{};

  int width_size{};
  int height_size{}; 
  
  BF_WindowSet::windowFlags window_Flags{ BF_WindowSet::window_empty_F };
   
  bool setWindowsInTop{};

  explicit WindowSettings() = default;

  explicit WindowSettings(
  BT_StringID windowName_ID_,
  BF_WindowSet::windowType window_T_,
  int width_size_,
  int height_size_,
  BF_WindowSet::windowFlags window_Flags_,
  bool setWindowsInTop_)
  {
   windowName_ID = windowName_ID_;
   
   window_T = window_T_;

   if((width_size_ == 0) || (height_size_ == 0))
    {
     if(!WindowDef::predifined_ResolutionWindow(height_size, width_size))
      {
       width_size = 1920;
       height_size = 1080;
      }
    }

   else
   {
    width_size = width_size_;
    height_size = height_size_;
   }

   if(window_Flags_ == BF_WindowSet::window_empty_F)
   {
    window_Flags_ = BF_WindowSet::window_OpenGL_F |  ///CHANGE THIS PRESET IN THE FUTURE, register the GPU to select the API, Vulkan API in future 
                    BF_WindowSet::window_hidden_F | 
                    BF_WindowSet::window_high_pixel_density_F | 
                    BF_WindowSet::window_resizable_F;
   }

    setWindowsInTop = setWindowsInTop_;
  }
  

  //uint8_t SetUserWindow{ false }; ////to identify if the user set the window settings | false = not defined by user | true = defined by user
  //if is set the windows settings, it needs to declare all the data types from this class settings
  //- Assigned the windowsName_ID from the locStr 
 };

 class Window
{
  private:
  WindowHandle* Window_Context{ nullptr };
  BT_WindowID windows_ID{};  
  BF_WindowSet::windowType window_T{}; 
  
  public:

  Window();
  ~Window(); 
 
 bool create_Window(const WindowSettings& Window_Settings);
 void* get_WindowHandle();
 const BT_WindowID* get_WindowID();
 
 bool exists();
 
 void destroy();
};

///THE MANAGER UTILITIES
///only see if the window exist or not
///
////CONTINUE HERE TO DECLARE 

 class WindowManager
{
  private:

  BT_Vector<Window> windows_container{};
 
  public:
  explicit WindowManager(){windows_container.resize(BF_WindowSet::count_windowT);};
  ~WindowManager();

  bool create_WindowContext(const WindowSettings& Window_Settings);
  bool contains_window(BT_WindowID window_ID); 

  void destroy_windows();

  Window* get_Window(BF_WindowSet::windowType window_ID);
  const Window* get_ConstWindowContext(BT_WindowID window_ID) const; 
 
};
}
///link the locString with this window platform to link the names of the platform 
///Probably create here the general window manager that the application requieres to create
//multiple windows


