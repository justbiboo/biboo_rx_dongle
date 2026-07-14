//======================================================
#include "user_module_manage.h"
#include "../../AAA_project_config.h"

#ifdef USER_HID_DONGLE_ENABLE
#include "hid/hid_dongle.h"
#endif

//======================================================
#ifdef USER_MODULE_MANAGE_DEBUG
#define user_module_manage_printf   printf
#else
#define user_module_manage_printf(...)
#endif

//======================================================
void userModuleManageInit(void)
{
    user_module_manage_printf("userModuleManageInit \r\n");

#ifdef USER_HID_DONGLE_ENABLE
    hidDongleDeviceInit();
#endif
}
