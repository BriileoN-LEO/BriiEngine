#pragma once

#include "Platform/Public/Platform_Brii/Platform_Memory.h"
#include "Platform/Public/Platform_Brii/Platform_Window.h"
#include "Platform/Public/Platform_Brii/Platform_Input.h"
#include "Platform/Public/Platform_Brii/Platform_FileSystem.h"
#include "Public/RHI_Settings/RHI_Factory.h"
#include "Public/Platform_Brii/Log_System/Platform_Log.h"
#include "systemManager/logger.h"
#include "Public/CoreSystems_Brii/Job_Schedule.h"
#include "Localization/LocalizationString_brii.h"
//#include "Settings/Settings_BriiEngine.h"
//#include "Settings/Settings_WindowEngine.h" 

namespace Application
{
 
  class EngineSettings
 {
  private:
 
  brii::WindowSettings WindowSet{}; ///For the principal window.
  brii::GraphicsSettings GraphicsSet{}; ///The general Graphics settings.

  public:

 explicit EngineSettings() = default;

 template<typename... ArgsWindow>
  explicit EngineSettings(ArgsWindow&&... argsW, brii::GraphicsSettings GraphicsSet_ = brii::predifined_GraphicsSettings()) : 
  WindowSet(brii::WindowSettings(std::forward<ArgsWindow>(argsW)...)), GraphicsSet(GraphicsSet_)
  {};

 template<typename... ArgsWindow>
  explicit EngineSettings(ArgsWindow&&... argsW) : 
  WindowSet(brii::WindowSettings(std::forward<ArgsWindow>(argsW)...)), GraphicsSet(brii::predifined_GraphicsSettings()){};

 
  ~EngineSettings();


  ////THIS
  template<typename... ArgsWindow>
  void insert_WindowSettings(ArgsWindow&&... argsW)
  {
   WindowSet = brii::WindowSettings(std::forward<ArgsWindow>(argsW)...); 
  };
  
  template<typename... ArgsGraphics>
  void insert_GraphicsSettings(ArgsGraphics&&... argsG)
  {
   GraphicsSet = brii::GraphicsSettings(std::forward<ArgsGraphics>(argsG)...);
  }

 // void insert_GraphicsSettings(brii::GraphicsSettings& gSet);

  const BF_EngineSet::render_API* get_RendererAPI();
  brii::GraphicsSettings& get_GraphicsSet();
  brii::WindowSettings& get_WindowSettings();
 };



  class BriiEngine
 {
  private:
 
  BT_UniquePtr<brii::MemoryManager> Memory_Manager;
  BT_UniquePtr<brii::MemoryMonitor> Memory_Monitor;
  BT_UniquePtr<brii::WindowManager> window_Manager;
  BT_UniquePtr<Brii_RHI_Manager> RHI_Manager;
  BT_UniquePtr<brii::InputManager> Input_Manager;  ///Prepare this Input Manager
  BT_UniquePtr<Brii_logManager> Log_Manager; ///THIS LOG CONTAINS ALL THE LOG TYPES FOR THE ENGINE
  BT_UniquePtr<Brii_FileSystem_Manager> FS_Manager; //Get control of all the files that is need to write 
  BT_UniquePtr<brii::JobSystem> JobSystem_Manager;
  BT_UniquePtr<brii::locString_Manager> locStr_Manager;
 

  //Main settings for the principal Window of the Engine 
  EngineSettings Engine_Settings{};

  public:

  ~BriiEngine();
 ///void insert_Settings(EngineSettings* Engine_Settings_);

  bool init_MemoryManager();
  bool init_locStrManager();
  bool init_MemoryMonitor();
  
  bool init_RHI();
  bool init_Window(); //Only initialize the principal window

  bool init_BriiEngine(); //INITIALIZE ALL SYSTEMS

  void run();

  void destroy_EngineBrii();

 };

/*
////QUIT THIS IN THE FUTURE 
///EXAMPLE IF I WILL HAVE MULTIPLE WINDOWS, HOW I WILL BE CREATE
 class Brii_UI_Engine
{
 private: 

  ///THIS LINK IS FOR THE WINDOW GET BY THE ENGINE, WITH THE WindowManager 
 Brii_Window* link_Window{};
 Brii_WindowSettings Window_Settings{};
  
 public:


};
*/

}
