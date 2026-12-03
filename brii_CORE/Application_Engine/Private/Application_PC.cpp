

#include <SDL3/SDL.h> 

#include "Application_Engine/Public/Application.h"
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

  const brii::GraphicsSettings* EngineSettings::get_GraphicsSet()
  {
   return &GraphicsSet;
  }

  brii::WindowSettings* EngineSettings::get_WindowSettings()
  {
   return &WindowSet;
  } 



 //------ENGINE BRII------

BriiEngine::~BriiEngine() = default;


 bool BriiEngine::init_Window()
 {
   if(!brii::init_video())
  {
   return false;
  } 

  int& height{Engine_Settings.get_WindowSettings()->height_size};
  int& width{Engine_Settings.get_WindowSettings()->width_size};
  
  ///SEE THE RESOLUTION OF THE WINDOW USER
  if(!WindowDef::predifined_ResolutionWindow(height, width)) ///Change this, see Gemini
  {
   return false;
  }
 

  
  
  return true;
 }

 bool BriiEngine::init_BriiEngine()
 {
  ////RHI Creation 
  BF_EngineSet::render_API rhi_api{BF_EngineSet::OpenGL_API};
  ///here change the API for Vulkan in the future

  RHI_Manager = BTL::make_unique<Brii_RHI_Manager>(); 
  Brii_RHI* RHI_ptr { RHI_Manager->get_RHI_RawPtr() };
  brii::create_API_RHI(RHI_ptr, rhi_api); 

  Engine_Settings.insert_GraphicsSettings
  (
   rhi_api,
   4,
   6
  );

  ///Window manager creation
  window_Manager = BTL::make_unique<brii::WindowManager>(); 

  //Window creation
  BF_WindowSet::windowFlags window_F {brii::map_windowFlag_RHI(rhi_api)}; 
  
   Engine_Settings.insert_WindowSettings(
   brii::save_str_hash("BriiEngine", BF_locString::briiEngine_presets_str_t), //Name of the windows BriiEngine, save the ID here
   BF_WindowSet::principal_WindowT, 
   1920,
   1080,
   window_F | BF_WindowSet::window_hidden_F | BF_WindowSet::window_resizable_F | BF_WindowSet::window_high_pixel_density_F,
   true
  );

  if(!init_Window())
  {
   return false;
  } 


 }

 void BriiEngine::destroy_EngineBrii()
 {
 
 }

}
