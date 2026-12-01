#include "llc_platform_error.h"

#if defined(LLC_ST)
::llc::err_t llc::error_t_from_st_hal_status(HAL_StatusTypeDef status) {
  ::llc::err_t value = llc::RESULT_HAL_ERROR;
  switch(status) {
  case HAL_OK     : value = ::llc::OS_OK     ; break;
  case HAL_ERROR  : value = ::llc::((err_t)-1)  ; break;
  case HAL_BUSY   : value = ::llc::OS_BUSY   ; break;
  case HAL_TIMEOUT: value = ::llc::OS_TIMEOUT; break;
  }
  return value;
}
#else
::llc::err_t llc::error_t_from_st_hal_status(s2_t status) { return status; }

#endif
