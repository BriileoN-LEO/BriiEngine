
#pragma once

#include "dataManager/dataTypes_brii.h"

namespace brii
{
  struct GraphicsHandle
  { 
   BT_u32 id {};
   bool is_valid(){ return id != 0u; };
  };

  struct TextureHandle
  {
   BT_u32 id{}; 
   bool is_valid(){ return id != 0u; };
  };
 
  struct ShaderHandle
  {
   BT_u32 id{};
   bool is_valid(){ return id != 0u; };
  };
  
  struct FrameBufferHandle
  {
   BT_u32 id{};
   bool is_valid(){ return id != 0u; };
  };
 
}
