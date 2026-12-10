#include "IGraphics_brii.h"


Brii_RHI* Brii_RHI_Manager::get_RHI_RawPtr() const
{
 return graphics_RHI.get();
}

bool Brii_RHI_Manager::init_RHI_API(void* windowHandle) const
{
 if(windowHandle == nullptr)
 {
  return false;
 }

 return graphics_RHI->Initialize_API(windowHandle);
}
