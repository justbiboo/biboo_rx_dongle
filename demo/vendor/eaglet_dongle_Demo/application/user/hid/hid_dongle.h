//======================================================
#ifndef __HID_DONGLE_H__
#define __HID_DONGLE_H__
//======================================================
#include "types.h"

#define HID_REPORT_ID_USB_OTA                   0xA0
#define HID_REPORT_ID_USB_OTA_SEND              0xA1
#define HID_REPORT_USB_OTA_PACKET_SIZE          0x07

/*! \brief uart device init*/
void hidDongleDeviceInit(void);

void (*hidDongleDeviceReceiveDataHandler)(u8* p_data, u16 length);

/*! \brief wire Led Device Rgb Set Value*/
//void wireLedDeviceRgbSetValue(u8 red, u8 green, u8 blue);

/*! \brief wire Led Device Rgb Set Proc*/
//void wireLedDeviceRgbSetProc(void);
#endif /*__HID_DONGLE_H__*/
