#pragma once 

#include "dataManager/dataTypes_brii.h"

namespace brii
{
  enum class RHI_CmdOp : BT_FlagsU8
  {  


  };  

 struct RHI_Cmd
 { 

 };

 class RHI_CmdList
 {
  private: 
  std::vector<RHI_Cmd> Command_List{};
	
  public:
  
  RHI_CmdList(){};  
  




 };

}




