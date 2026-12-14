

#include <SDL3/SDL.h> 

#include "../Public/Application.h"
#include "Public/Graphics_Interface/IGraphics_brii.h"
#include "Public/Platform_Brii/Platform_Window.h" 
#include "Localization/Public/LocStr_Calls.h" //to link the locStr_manager to calls

namespace Application
{ 
  EngineSettings::~EngineSettings() = default;

  ////THIS
 // void EngineSettings::insert_WindowSettings(brii::WindowSettings& wSet){};  
//  void insert_GraphicsSettings(brii::GraphicsSettings& gSet){};

  const BF_EngineSet::render_API* EngineSettings::get_RendererAPI() 
  {
   return &GraphicsSet.API;
  }

  brii::GraphicsSettings& EngineSettings::get_GraphicsSet() 
  {
   return GraphicsSet;
  }

  brii::WindowSettings& EngineSettings::get_WindowSettings()
  {
   return WindowSet;
  } 



 //------ENGINE BRII------

BriiEngine::~BriiEngine() = default;


 bool BriiEngine::init_RHI()
 {
  RHI_Manager = BTL::make_unique<Brii_RHI_Manager>(); 
  Brii_RHI* RHI_ptr { RHI_Manager->get_RHI_RawPtr() };
  brii::create_API_RHI(RHI_ptr, Engine_Settings.get_GraphicsSet(), BF_EngineSet::OpenGL_API);

  return true;
 }

 bool BriiEngine::init_Window()
{
  ///Window manager creation
  window_Manager = BTL::make_unique<brii::WindowManager>(); 
 
  //Window creation
  BF_WindowSet::windowFlags window_F { brii::map_windowFlag_RHI(Engine_Settings.get_GraphicsSet().API) }; 

  //init video
   if(!brii::init_video())
  {
   return false;
  } 

 //--Settings window creation--
  int height{};
  int width{};
  
  ///SEE THE RESOLUTION OF THE WINDOW USER
  if(!WindowDef::predifined_ResolutionWindow(height, width)) ///Change this, see Gemini
  {
   return false;
  }

  Engine_Settings.insert_WindowSettings(
   brii::save_str_hash("BriiEngine", BF_locString::briiEngine_presets_str_t), //Name of the windows BriiEngine, save the ID here
   BF_WindowSet::principal_WindowT, 
   height,
   width,
   window_F | BF_WindowSet::window_hidden_F | BF_WindowSet::window_resizable_F | BF_WindowSet::window_high_pixel_density_F,
   true
  );
 
 //---------------------------
 
  ///Creation of windows and return
  return window_Manager->create_WindowContext(Engine_Settings.get_WindowSettings()); 
 }



 bool BriiEngine::init_BriiEngine()
 {
  ////1. RHI inialization, only the settings | link the API/RHI class(virtual) with the RHI class of application 
   if(!init_RHI())
  {
   return false;
  } 
  
  ////2. Window creation | context of SDL | Principal window
  if(!init_Window())
  {
   return false;
  } 

  ////3. RHI API context creation
  brii::Window* principal_window {window_Manager->get_Window(BF_WindowSet::principal_WindowT)};
  if(!RHI_Manager->init_RHI_API(principal_window->get_WindowHandle()))
 {
  window_Manager->destroy_windows();
  return false;
 }

 ////CONTINUE HERE 11/12/2026
 ///- Complete the GPU device info in RHI initialization
 ///- Continue making the RHI and the investigation of CMD to the JobSystem
 ///- Investigate how to write the functiones of the RHI OpenGL
 ///- Create the JobSystem
 ///- Create the RHI to abstract OpenGL

 return true;
 }

 void BriiEngine::destroy_EngineBrii()
 {
 
 }

}
