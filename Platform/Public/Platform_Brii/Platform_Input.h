#pragma once
#include "dataManager/dataTypes_brii.h"

struct InputEventHandle;


namespace brii
{
 class InputManager
 {
  private:
  InputEventHandle* cursor{nullptr};

  public: 

  InputManager();

 };

}
