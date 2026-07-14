//======================================================
#include "../user_module_manage.h"
#include "hid_dongle.h"
#include "../../../AAA_project_config.h"

//======================================================

#ifdef USER_HID_DONGLE_ENABLE
//======================================================

typedef struct
{
    unsigned char param[HID_REPORT_USB_OTA_PACKET_SIZE];
}HID_DONGLE_SEND_DATA_T;
static HID_DONGLE_SEND_DATA_T send_payload;


typedef struct
{
    unsigned char report_id;
    unsigned char param[HID_REPORT_USB_OTA_PACKET_SIZE];
}HID_DONGLE_RECEIVE_DATA_T;
//static HID_DONGLE_RECEIVE_DATA_T receive_payload;


u8 hidDongleDeviceSendData(u8* p_data, u16 length)
{
    bool send_result = false;

    if (p_data != NULL)
    {
        if (length <= HID_REPORT_USB_OTA_PACKET_SIZE)
        {
            memset(send_payload.param, 0, HID_REPORT_USB_OTA_PACKET_SIZE);
            memcpy(send_payload.param, p_data, length);
            printf("app_usb_hid_ota_send_data");
            send_result = true;
            usb_mouse_hid_report_aaa(HID_REPORT_ID_USB_OTA_SEND, (unsigned char*) &send_payload, HID_REPORT_USB_OTA_PACKET_SIZE);
        }
        else
        {
            printf("app_usb_hid_ota_send_data send data fail,data to long, max:%d", HID_REPORT_USB_OTA_PACKET_SIZE);
        }
    }
    else
    {
        printf("app_usb_hid_ota_send_data send data fail, is null");
    }

    return send_result;
}

void hidDongleDeviceSendOtaDataTest(void)
{
    /*test buff*/
    static u8 send_data_buff[HID_REPORT_USB_OTA_PACKET_SIZE] = {0};
    send_data_buff[0]= 0x77;
    send_data_buff[1]= 0xbb;
    send_data_buff[2]= 0x11;
    send_data_buff[3]= 0x22;
    send_data_buff[4]= 0x33;
    //memcpy(send_data_buff, p_data, length);

    hidDongleDeviceSendData((unsigned char*) send_data_buff, HID_REPORT_USB_OTA_PACKET_SIZE);
}

/*! \brief register data process callbak func*/
void  hidDongleDeviceReceiveDataRegister(void (*callbak_func)(u8* p_data, u16 length))
{
    hidDongleDeviceReceiveDataHandler = callbak_func;
}

void hidDongleDeviceReceiveDataHandle(u8* p_data, u16 length)
{
    printf("hidDongleDeviceReceiveDataHandle length:0x%02x\n",length);

    //static u8 host_cmd_biboo[7] = {0};
    HID_DONGLE_RECEIVE_DATA_T *pPayload_data = (HID_DONGLE_RECEIVE_DATA_T *)p_data;

    //memcpy(pPayload_data->param, p_data, length);
    hidDongleDeviceSendData(pPayload_data->param, length-1);
    //printf("hidDongleDeviceReceiveDataHandle host_cmd:0x%x 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x\n",host_cmd_biboo[0],host_cmd_biboo[1],host_cmd_biboo[2],host_cmd_biboo[3],host_cmd_biboo[4],host_cmd_biboo[5],host_cmd_biboo[6]);
}

//======================================================
/*! \brief uart device init*/
void hidDongleDeviceInit(void)
{
    printf("hidDongleDeviceInit \n");
    hidDongleDeviceReceiveDataRegister(hidDongleDeviceReceiveDataHandle);
}

#endif

