/**
 *
 * Licensed to the Apache Software Foundation (ASF) under one or more
 * contributor license agreements.  See the NOTICE file distributed with
 * this work for additional information regarding copyright ownership.  The
 * ASF licenses this file to you under the Apache License, Version 2.0 (the
 * "License"); you may not use this file except in compliance with the
 * License.  You may obtain a copy of the License at
 *
 *   http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.  See the
 * License for the specific language governing permissions and limitations
 * under the License.
 *
 */

#include "config.h"
#include "raw_config.h"
#include "interface.h"
#include "hardware_id.h"

#ifndef WBVAL
#define WBVAL(x) (unsigned char)((x) & 0xFF), (unsigned char)(((x) >> 8) & 0xFF)
#endif

/*!< USBD CONFIG */
#define USBD_VERSION 0x0200
#define USBD_PRODUCT_VERSION DEVICE_VER
#ifndef VENDOR_ID
#define USBD_VID 0x34b7
#else
#define USBD_VID VENDOR_ID
#endif
#ifndef PRODUCT_ID
#define USBD_PID 0xffff
#else
#define USBD_PID PRODUCT_ID
#endif
#define USBD_MAX_POWER 0xfa
#define USBD_LANGID_STRING 1033

#ifdef JOYSTICK_ENABLE
#define USBD_CONFIG_DESCRIPTOR_SIZE (73 + 32)
#else
#define USBD_CONFIG_DESCRIPTOR_SIZE (73)
#endif
#define USBD_XINPUT_CONFIG_DESCRIPTOR_SIZE (73 + 40)

#define USBD_INTERVAL            0x01

#if 0
/*!< USBD ENDPOINT CONFIG */
#define USBD_IF0_AL0_EP0_ADDR 0x81
#define USBD_IF0_AL0_EP0_SIZE 0x20
#define USBD_IF0_AL0_EP0_INTERVAL USBD_INTERVAL

#define USBD_IF0_AL0_EP1_ADDR 0x02
#define USBD_IF0_AL0_EP1_SIZE 0x20
#define USBD_IF0_AL0_EP1_INTERVAL USBD_INTERVAL

#define USBD_IF1_AL0_EP0_ADDR 0x83
#define USBD_IF1_AL0_EP0_SIZE 0x20
#define USBD_IF1_AL0_EP0_INTERVAL USBD_INTERVAL

#define USBD_IF1_AL0_EP1_ADDR 0x04
#define USBD_IF1_AL0_EP1_SIZE 0x20
#define USBD_IF1_AL0_EP1_INTERVAL USBD_INTERVAL
#else

/*!< USBD ENDPOINT CONFIG */
#define USBD_IF0_AL0_EP0_ADDR 0x83
#define USBD_IF0_AL0_EP0_SIZE 0x20
#define USBD_IF0_AL0_EP0_INTERVAL USBD_INTERVAL

#define USBD_IF0_AL0_EP1_ADDR 0x03
#define USBD_IF0_AL0_EP1_SIZE 0x20
#define USBD_IF0_AL0_EP1_INTERVAL USBD_INTERVAL

#define USBD_IF1_AL0_EP0_ADDR 0x82
#define USBD_IF1_AL0_EP0_SIZE HID_RAW_USAGE_IN_SIZE
#define USBD_IF1_AL0_EP0_INTERVAL USBD_INTERVAL

#define USBD_IF1_AL0_EP1_ADDR 0x02
#define USBD_IF1_AL0_EP1_SIZE HID_RAW_USAGE_OUT_SIZE
#define USBD_IF1_AL0_EP1_INTERVAL USBD_INTERVAL

#define USBD_IF2_AL0_EP0_ADDR 0x81
#define USBD_IF2_AL0_EP0_SIZE 0x20
#define USBD_IF2_AL0_EP0_INTERVAL USBD_INTERVAL

#define USBD_IF2_AL0_EP1_ADDR 0x01
#define USBD_IF2_AL0_EP1_SIZE 0x20
#define USBD_IF2_AL0_EP1_INTERVAL USBD_INTERVAL
#endif

/*!< USBD HID CONFIG */
#define USBD_HID_VERSION 0x0111
#define USBD_HID_COUNTRY_CODE 0
#ifdef JOYSTICK_ENABLE
#define USBD_IF0_AL0_HID_REPORT_DESC_SIZE            (233)
#define USBD_IF0_AL0_HID_AND_XINPUT_REPORT_DESC_SIZE (233)
#define USBD_IF2_AL0_HID_JOYSTICK_REPORT_DESC_SIZE   (52)
#else
#define USBD_IF0_AL0_HID_REPORT_DESC_SIZE (231)
#endif
#define USBD_IF1_AL0_HID_REPORT_DESC_SIZE 34

#define HID_VALUE_16(v) ((uint8_t)(v & 0xFF)), ((uint8_t)(v >> 8))
// clang-format off

__attribute__ ((section(".xpi0_user"),used)) const uint32_t keyboard_id = ((USBD_VID<<16)&0xffff0000) | ((USBD_PID)&0x0000ffff);

/*!< USBD Descriptor — non-const so usb_serial_number_init() can patch the
 *   string-3 serial-number descriptor at runtime from hardware UUID. */
unsigned char usbd_descriptor[] = {
    /********************************************** Device Descriptor */
    0x12,                                       /*!< bLength */
    0x01,                                       /*!< bDescriptorType */
    WBVAL(USBD_VERSION),                        /*!< bcdUSB */
    0x00,                                       /*!< bDeviceClass */
    0x00,                                       /*!< bDeviceSubClass */
    0x00,                                       /*!< bDeviceProtocol */
    0x40,                                       /*!< bMaxPacketSize */
    WBVAL(USBD_VID),                            /*!< idVendor */
    WBVAL(USBD_PID),                            /*!< idProduct */
    WBVAL(USBD_PRODUCT_VERSION),                /*!< bcdDevice */
    0x01,                                       /*!< iManufacturer */
    0x02,                                       /*!< iProduct */
    0x03,                                       /*!< iSerial */
    0x01,                                       /*!< bNumConfigurations */
    /********************************************** Config Descriptor */
    0x09,                                       /*!< bLength */
    0x02,                                       /*!< bDescriptorType */
    WBVAL(USBD_CONFIG_DESCRIPTOR_SIZE),         /*!< wTotalLength */
#ifdef JOYSTICK_ENABLE
    0x03,                                       /*!< bNumInterfaces */
#else
    0x02,                                       /*!< bNumInterfaces */
#endif
    0x01,                                       /*!< bConfigurationValue */
    0x00,                                       /*!< iConfiguration */
    0xa0,                                       /*!< bmAttributes */
    USBD_MAX_POWER,                             /*!< bMaxPower */
    /********************************************** Interface 0 Alternate 0 Descriptor */
    0x09,                                       /*!< bLength */
    0x04,                                       /*!< bDescriptorType */
    0x00,                                       /*!< bInterfaceNumber */
    0x00,                                       /*!< bAlternateSetting */
    0x02,                                       /*!< bNumEndpoints */
    0x03,                                       /*!< bInterfaceClass */
    0x01,                                       /*!< bInterfaceSubClass */
    0x01,                                       /*!< bInterfaceProtocol */
    0x00,                                       /*!< iInterface */
    /********************************************** Class Specific Descriptor of HID */
    0x09,                                       /*!< bLength */
    0x21,                                       /*!< bDescriptorType */
    WBVAL(USBD_HID_VERSION),                    /*!< bcdHID */
    USBD_HID_COUNTRY_CODE,                      /*!< bCountryCode */
    0x01,                                       /*!< bNumDescriptors */
    0x22,                                       /*!< bDescriptorType */
    WBVAL(USBD_IF0_AL0_HID_REPORT_DESC_SIZE),   /*!< wItemLength */
    /********************************************** Endpoint 0 Descriptor */
    0x07,                                       /*!< bLength */
    0x05,                                       /*!< bDescriptorType */
    USBD_IF0_AL0_EP0_ADDR,                      /*!< bEndpointAddress */
    0x03,                                       /*!< bmAttributes */
    WBVAL(USBD_IF0_AL0_EP0_SIZE),               /*!< wMaxPacketSize */
    USBD_IF0_AL0_EP0_INTERVAL,                  /*!< bInterval */
    /********************************************** Endpoint 1 Descriptor */
    0x07,                                       /*!< bLength */
    0x05,                                       /*!< bDescriptorType */
    USBD_IF0_AL0_EP1_ADDR,                      /*!< bEndpointAddress */
    0x03,                                       /*!< bmAttributes */
    WBVAL(USBD_IF0_AL0_EP1_SIZE),               /*!< wMaxPacketSize */
    USBD_IF0_AL0_EP1_INTERVAL,                  /*!< bInterval */
    /********************************************** Interface 1 Alternate 0 Descriptor */
    0x09,                                       /*!< bLength */
    0x04,                                       /*!< bDescriptorType */
    0x01,                                       /*!< bInterfaceNumber */
    0x00,                                       /*!< bAlternateSetting */
    0x02,                                       /*!< bNumEndpoints */
    0x03,                                       /*!< bInterfaceClass */
    0x00,                                       /*!< bInterfaceSubClass */
    0x00,                                       /*!< bInterfaceProtocol */
    0x00,                                       /*!< iInterface */
    /********************************************** Class Specific Descriptor of HID */
    0x09,                                       /*!< bLength */
    0x21,                                       /*!< bDescriptorType */
    WBVAL(USBD_HID_VERSION),                    /*!< bcdHID */
    USBD_HID_COUNTRY_CODE,                      /*!< bCountryCode */
    0x01,                                       /*!< bNumDescriptors */
    0x22,                                       /*!< bDescriptorType */
    WBVAL(USBD_IF1_AL0_HID_REPORT_DESC_SIZE),   /*!< wItemLength */
    /********************************************** Endpoint 0 Descriptor */
    0x07,                                       /*!< bLength */
    0x05,                                       /*!< bDescriptorType */
    USBD_IF1_AL0_EP0_ADDR,                      /*!< bEndpointAddress */
    0x03,                                       /*!< bmAttributes */
    WBVAL(USBD_IF1_AL0_EP0_SIZE),               /*!< wMaxPacketSize */
    USBD_IF1_AL0_EP0_INTERVAL,                  /*!< bInterval */
    /********************************************** Endpoint 1 Descriptor */
    0x07,                                       /*!< bLength */
    0x05,                                       /*!< bDescriptorType */
    USBD_IF1_AL0_EP1_ADDR,                      /*!< bEndpointAddress */
    0x03,                                       /*!< bmAttributes */
    WBVAL(USBD_IF1_AL0_EP1_SIZE),               /*!< wMaxPacketSize */
    USBD_IF1_AL0_EP1_INTERVAL,                  /*!< bInterval */
#ifdef JOYSTICK_ENABLE
    /********************************************** Interface 2 Alternate 0 Descriptor (Joystick) */
    0x09,                                       /*!< bLength */
    0x04,                                       /*!< bDescriptorType */
    0x02,                                       /*!< bInterfaceNumber */
    0x00,                                       /*!< bAlternateSetting */
    0x02,                                       /*!< bNumEndpoints */
    0x03,                                       /*!< bInterfaceClass (HID) */
    0x00,                                       /*!< bInterfaceSubClass */
    0x00,                                       /*!< bInterfaceProtocol */
    0x00,                                       /*!< iInterface */
    /********************************************** Class Specific Descriptor of HID */
    0x09,                                       /*!< bLength */
    0x21,                                       /*!< bDescriptorType */
    WBVAL(USBD_HID_VERSION),                    /*!< bcdHID */
    USBD_HID_COUNTRY_CODE,                      /*!< bCountryCode */
    0x01,                                       /*!< bNumDescriptors */
    0x22,                                       /*!< bDescriptorType */
    WBVAL(USBD_IF2_AL0_HID_JOYSTICK_REPORT_DESC_SIZE),   /*!< wItemLength */
    /********************************************** Endpoint 0 Descriptor */
    0x07,                                       /*!< bLength */
    0x05,                                       /*!< bDescriptorType */
    USBD_IF2_AL0_EP0_ADDR,                      /*!< bEndpointAddress */
    0x03,                                       /*!< bmAttributes */
    WBVAL(USBD_IF2_AL0_EP0_SIZE),               /*!< wMaxPacketSize */
    USBD_IF2_AL0_EP0_INTERVAL,                  /*!< bInterval */
    /********************************************** Endpoint 1 Descriptor */
    0x07,                                       /*!< bLength */
    0x05,                                       /*!< bDescriptorType */
    USBD_IF2_AL0_EP1_ADDR,                      /*!< bEndpointAddress */
    0x03,                                       /*!< bmAttributes */
    WBVAL(USBD_IF2_AL0_EP1_SIZE),               /*!< wMaxPacketSize */
    USBD_IF2_AL0_EP1_INTERVAL,                  /*!< bInterval */
#endif
    /********************************************** Language ID String Descriptor */
    0x04,                                       /*!< bLength */
    0x03,                                       /*!< bDescriptorType */
    WBVAL(USBD_LANGID_STRING),                  /*!< wLangID0 */
    /********************************************** String 1 Descriptor */  
    /* Manufacturer Name - configured from keychron_config.h */
#ifdef KB_USB_MANUFACTURER_STRING_DESCRIPTOR
    KB_USB_MANUFACTURER_STRING_DESCRIPTOR,
#else
    /* Default: Keychron */  
    0x12,                                       /*!< bLength */  
    0x03,                                       /*!< bDescriptorType */  
    0x4B, 0x00,                                 /*!< 'K' wcChar0 */  
    0x65, 0x00,                                 /*!< 'e' wcChar1 */  
    0x79, 0x00,                                 /*!< 'y' wcChar2 */  
    0x63, 0x00,                                 /*!< 'c' wcChar3 */  
    0x68, 0x00,                                 /*!< 'h' wcChar4 */  
    0x72, 0x00,                                 /*!< 'r' wcChar5 */  
    0x6F, 0x00,                                 /*!< 'o' wcChar6 */  
    0x6E, 0x00,                                 /*!< 'n' wcChar7 */  
#endif
    /********************************************** String 2 Descriptor */  
    /* Product Name - configured from keychron_config.h */
    KB_USB_PRODUCT_STRING_DESCRIPTOR,
    /********************************************** String 3 Descriptor */
    /* Serial number — placeholder filled at runtime by usb_serial_number_init().
     * 32 hex chars → 2 + 32*2 = 66 bytes (0x42). */
    0x42,                                       /*!< bLength */
    0x03,                                       /*!< bDescriptorType */
    '0',0,'0',0,'0',0,'0',0, '0',0,'0',0,'0',0,'0',0,
    '0',0,'0',0,'0',0,'0',0, '0',0,'0',0,'0',0,'0',0,
    '0',0,'0',0,'0',0,'0',0, '0',0,'0',0,'0',0,'0',0,
    '0',0,'0',0,'0',0,'0',0, '0',0,'0',0,'0',0,'0',0,
    /********************************************** Device Qualifier Descriptor */
    0x0a,                                       /*!< bLength */
    0x06,                                       /*!< bDescriptorType */
    WBVAL(USBD_VERSION),                        /*!< bcdUSB */
    0x00,                                       /*!< bDeviceClass */
    0x00,                                       /*!< bDeviceSubClass */
    0x00,                                       /*!< bDeviceProtocol */
    0x40,                                       /*!< bMaxPacketSize0 */
    0x01,                                       /*!< bNumConfigurations */
    0x00,                                       /*!< bReserved */
    0x00,
};

/*!< USBD XINPUT Descriptor — non-const so usb_serial_number_init() can patch the
 *   string-3 serial-number descriptor at runtime from hardware UUID. */
unsigned char usbd_descriptor_xinput[] = {
    /********************************************** Device Descriptor */
    0x12,                                       /*!< bLength */
    0x01,                                       /*!< bDescriptorType */
    WBVAL(USBD_VERSION),                        /*!< bcdUSB */
    0x00,                                       /*!< bDeviceClass */
    0x00,                                       /*!< bDeviceSubClass */
    0x00,                                       /*!< bDeviceProtocol */
    0x40,                                       /*!< bMaxPacketSize */
    WBVAL(USBD_VID),                            /*!< idVendor */
    WBVAL(USBD_PID),                            /*!< idProduct */
    WBVAL(USBD_PRODUCT_VERSION),                /*!< bcdDevice */
    0x01,                                       /*!< iManufacturer */
    0x02,                                       /*!< iProduct */
    0x03,                                       /*!< iSerial */
    0x01,                                       /*!< bNumConfigurations */
    /********************************************** Config Descriptor */
    0x09,                                       /*!< bLength */
    0x02,                                       /*!< bDescriptorType */
    WBVAL(USBD_XINPUT_CONFIG_DESCRIPTOR_SIZE),         /*!< wTotalLength */
    0x03,                                       /*!< bNumInterfaces */
    0x01,                                       /*!< bConfigurationValue */
    0x00,                                       /*!< iConfiguration */
    0xa0,                                       /*!< bmAttributes */
    USBD_MAX_POWER,                             /*!< bMaxPower */
    /********************************************** Interface 0 Alternate 0 Descriptor */
    0x09,                                       /*!< bLength */
    0x04,                                       /*!< bDescriptorType */
    0x00,                                       /*!< bInterfaceNumber */
    0x00,                                       /*!< bAlternateSetting */
    0x02,                                       /*!< bNumEndpoints */
    0x03,                                       /*!< bInterfaceClass */
    0x01,                                       /*!< bInterfaceSubClass */
    0x01,                                       /*!< bInterfaceProtocol */
    0x00,                                       /*!< iInterface */
    /********************************************** Class Specific Descriptor of HID */
    0x09,                                       /*!< bLength */
    0x21,                                       /*!< bDescriptorType */
    WBVAL(USBD_HID_VERSION),                    /*!< bcdHID */
    USBD_HID_COUNTRY_CODE,                      /*!< bCountryCode */
    0x01,                                       /*!< bNumDescriptors */
    0x22,                                       /*!< bDescriptorType */
    WBVAL(USBD_IF0_AL0_HID_AND_XINPUT_REPORT_DESC_SIZE),   /*!< wItemLength */
    /********************************************** Endpoint 0 Descriptor */
    0x07,                                       /*!< bLength */
    0x05,                                       /*!< bDescriptorType */
    USBD_IF0_AL0_EP0_ADDR,                      /*!< bEndpointAddress */
    0x03,                                       /*!< bmAttributes */
    WBVAL(USBD_IF0_AL0_EP0_SIZE),               /*!< wMaxPacketSize */
    USBD_IF0_AL0_EP0_INTERVAL,                  /*!< bInterval */
    /********************************************** Endpoint 1 Descriptor */
    0x07,                                       /*!< bLength */
    0x05,                                       /*!< bDescriptorType */
    USBD_IF0_AL0_EP1_ADDR,                      /*!< bEndpointAddress */
    0x03,                                       /*!< bmAttributes */
    WBVAL(USBD_IF0_AL0_EP1_SIZE),               /*!< wMaxPacketSize */
    USBD_IF0_AL0_EP1_INTERVAL,                  /*!< bInterval */
    /********************************************** Interface 1 Alternate 0 Descriptor */
    0x09,                                       /*!< bLength */
    0x04,                                       /*!< bDescriptorType */
    0x01,                                       /*!< bInterfaceNumber */
    0x00,                                       /*!< bAlternateSetting */
    0x02,                                       /*!< bNumEndpoints */
    0x03,                                       /*!< bInterfaceClass */
    0x00,                                       /*!< bInterfaceSubClass */
    0x00,                                       /*!< bInterfaceProtocol */
    0x00,                                       /*!< iInterface */
    /********************************************** Class Specific Descriptor of HID */
    0x09,                                       /*!< bLength */
    0x21,                                       /*!< bDescriptorType */
    WBVAL(USBD_HID_VERSION),                    /*!< bcdHID */
    USBD_HID_COUNTRY_CODE,                      /*!< bCountryCode */
    0x01,                                       /*!< bNumDescriptors */
    0x22,                                       /*!< bDescriptorType */
    WBVAL(USBD_IF1_AL0_HID_REPORT_DESC_SIZE),   /*!< wItemLength */
    /********************************************** Endpoint 0 Descriptor */
    0x07,                                       /*!< bLength */
    0x05,                                       /*!< bDescriptorType */
    USBD_IF1_AL0_EP0_ADDR,                      /*!< bEndpointAddress */
    0x03,                                       /*!< bmAttributes */
    WBVAL(USBD_IF1_AL0_EP0_SIZE),               /*!< wMaxPacketSize */
    USBD_IF1_AL0_EP0_INTERVAL,                  /*!< bInterval */
    /********************************************** Endpoint 1 Descriptor */
    0x07,                                       /*!< bLength */
    0x05,                                       /*!< bDescriptorType */
    USBD_IF1_AL0_EP1_ADDR,                      /*!< bEndpointAddress */
    0x03,                                       /*!< bmAttributes */
    WBVAL(USBD_IF1_AL0_EP1_SIZE),               /*!< wMaxPacketSize */
    USBD_IF1_AL0_EP1_INTERVAL,                  /*!< bInterval */
    /********************************************** Interface 2 Alternate 0 Descriptor */
#ifdef XINPUT_ENABLE
    0x09,                                       /*!< bLength */
    0x04,                                       /*!< bDescriptorType */
    0x02,                                       /*!< bInterfaceNumber */
    0x00,                                       /*!< bAlternateSetting */
    0x02,                                       /*!< bNumEndpoints */
    0xff,                                       /*!< bInterfaceClass */
    0x5d,                                       /*!< bInterfaceSubClass */
    0x01,                                       /*!< bInterfaceProtocol */
    0x00,                                       /*!< iInterface */
    /********************************************** Class Specific Descriptor of HID */
    0x11,                                       /*!< bLength */
    0x21,                                       /*!< bDescriptorType */
    0x00, 0x01, 0x01, 0x25,
    USBD_IF2_AL0_EP0_ADDR, 0x14, 0x00, 0x00,
    0x00, 0x00, 0x13, USBD_IF2_AL0_EP1_ADDR,
    0x08, 0x00, 0x00,
    /********************************************** Endpoint 0 Descriptor */
    0x07,                                       /*!< bLength */
    0x05,                                       /*!< bDescriptorType */
    USBD_IF2_AL0_EP0_ADDR,                      /*!< bEndpointAddress */
    0x03,                                       /*!< bmAttributes */
    WBVAL(USBD_IF2_AL0_EP0_SIZE),               /*!< wMaxPacketSize */
    USBD_IF1_AL0_EP0_INTERVAL,                  /*!< bInterval */
    /********************************************** Endpoint 1 Descriptor */
    0x07,                                       /*!< bLength */
    0x05,                                       /*!< bDescriptorType */
    USBD_IF2_AL0_EP1_ADDR,                      /*!< bEndpointAddress */
    0x03,                                       /*!< bmAttributes */
    WBVAL(USBD_IF2_AL0_EP1_SIZE),               /*!< wMaxPacketSize */
    USBD_IF2_AL0_EP1_INTERVAL,                  /*!< bInterval */
#endif
    /********************************************** Language ID String Descriptor */
    0x04,                                       /*!< bLength */
    0x03,                                       /*!< bDescriptorType */
    WBVAL(USBD_LANGID_STRING),                  /*!< wLangID0 */
    /********************************************** String 1 Descriptor */  
    /* Manufacturer Name - configured from keychron_config.h */
#ifdef KB_USB_MANUFACTURER_STRING_DESCRIPTOR
    KB_USB_MANUFACTURER_STRING_DESCRIPTOR,
#else
    /* Default: Keychron */  
    0x12,                                       /*!< bLength */  
    0x03,                                       /*!< bDescriptorType */  
    0x4B, 0x00,                                 /*!< 'K' wcChar0 */  
    0x65, 0x00,                                 /*!< 'e' wcChar1 */  
    0x79, 0x00,                                 /*!< 'y' wcChar2 */  
    0x63, 0x00,                                 /*!< 'c' wcChar3 */  
    0x68, 0x00,                                 /*!< 'h' wcChar4 */  
    0x72, 0x00,                                 /*!< 'r' wcChar5 */  
    0x6F, 0x00,                                 /*!< 'o' wcChar6 */  
    0x6E, 0x00,                                 /*!< 'n' wcChar7 */  
#endif
    /********************************************** String 2 Descriptor */  
    /* Product Name - configured from keychron_config.h */
    KB_USB_PRODUCT_STRING_DESCRIPTOR,
    /********************************************** String 3 Descriptor */
    /* Serial number — placeholder filled at runtime by usb_serial_number_init().
     * 32 hex chars → 2 + 32*2 = 66 bytes (0x42). */
    0x42,                                       /*!< bLength */
    0x03,                                       /*!< bDescriptorType */
    '0',0,'0',0,'0',0,'0',0, '0',0,'0',0,'0',0,'0',0,
    '0',0,'0',0,'0',0,'0',0, '0',0,'0',0,'0',0,'0',0,
    '0',0,'0',0,'0',0,'0',0, '0',0,'0',0,'0',0,'0',0,
    '0',0,'0',0,'0',0,'0',0, '0',0,'0',0,'0',0,'0',0,
    /********************************************** Device Qualifier Descriptor */
    0x0a,                                       /*!< bLength */
    0x06,                                       /*!< bDescriptorType */
    WBVAL(USBD_VERSION),                        /*!< bcdUSB */
    0x00,                                       /*!< bDeviceClass */
    0x00,                                       /*!< bDeviceSubClass */
    0x00,                                       /*!< bDeviceProtocol */
    0x40,                                       /*!< bMaxPacketSize0 */
    0x01,                                       /*!< bNumConfigurations */
    0x00,                                       /*!< bReserved */
    0x00,
};


/*!< USBD HID REPORT 0 Descriptor */
const unsigned char usbd_hid_0_report_descriptor[] = {
    0x05, 0x01,       // USAGE_PAGE (Generic Desktop)
    0x09, 0x06,       // USAGE (Keyboard)
    0xa1, 0x01,       // COLLECTION (Application)
    0x85, 0x01,       //   REPORT_ID (1)
    0x05, 0x07,       //   USAGE_PAGE (Keyboard)
    0x19, 0xe0,       //   USAGE_MINIMUM (Keyboard LeftControl)
    0x29, 0xe7,       //   USAGE_MAXIMUM (Keyboard Right GUI)
    0x15, 0x00,       //   LOGICAL_MINIMUM (0)
    0x25, 0x01,       //   LOGICAL_MAXIMUM (1)
    0x95, 0x08,       //   REPORT_COUNT (8)
    0x75, 0x01,       //   REPORT_SIZE (1)
    0x81, 0x02,       //   INPUT (Data,Var,Abs)
    0x95, 0x01,       //   REPORT_COUNT (1)
    0x75, 0x08,       //   REPORT_SIZE (8)
    0x81, 0x01,       //   INPUT (Cnst,Ary,Abs)
    0x05, 0x07,       //   USAGE_PAGE (Keyboard)
    0x19, 0x00,       //   USAGE_MINIMUM (0)
    0x2a, 0xff,0x00,       //   USAGE_MAXIMUM (239)
    0x15, 0x00,       //   LOGICAL_MINIMUM (0)
    0x26, 0xff,0x00,       //   LOGICAL_MAXIMUM (239)
    0x95, 0x06,       //   REPORT_COUNT (6)
    0x75, 0x08,       //   REPORT_SIZE (8)
    0x81, 0x00,       //   INPUT (Data,Ary,Abs)
    0x05, 0x08,       //   USAGE_PAGE (LEDs)
    0x19, 0x01,       //   USAGE_MINIMUM (Num Lock)
    0x29, 0x05,       //   USAGE_MAXIMUM (Kana)
    0x95, 0x05,       //   REPORT_COUNT (5)
    0x75, 0x01,       //   REPORT_SIZE (1)
    0x91, 0x02,       //   OUTPUT (Data,Var,Abs)
    0x95, 0x01,       //   REPORT_COUNT (1)
    0x75, 0x03,       //   REPORT_SIZE (3)
    0x91, 0x01,       //   OUTPUT (Cnst,Ary,Abs)
    0xc0,             // END_COLLECTION
    0x05, 0x01,       // USAGE_PAGE (Generic Desktop)
    0x09, 0x02,       // USAGE (Mouse)
    0xa1, 0x01,       // COLLECTION (Application)
    0x85, 0x02,       //   REPORT_ID (2)
    0x09, 0x01,       //   USAGE (Pointer)
    0xa1, 0x00,       //   COLLECTION (Physical)
    0x05, 0x09,       //     USAGE_PAGE (Button)
    0x19, 0x01,       //     USAGE_MINIMUM (Button 1)
    0x29, 0x08,       //     USAGE_MAXIMUM (Button 8)
    0x15, 0x00,       //     LOGICAL_MINIMUM (0)
    0x25, 0x01,       //     LOGICAL_MAXIMUM (1)
    0x95, 0x08,       //     REPORT_COUNT (8)
    0x75, 0x01,       //     REPORT_SIZE (1)
    0x81, 0x02,       //     INPUT (Data,Var,Abs)
    0x05, 0x01,       //     USAGE_PAGE (Generic Desktop)
    0x09, 0x30,       //     USAGE (X)
    0x09, 0x31,       //     USAGE (Y)
    0x15, 0x81,       //     LOGICAL_MINIMUM (-127)
    0x25, 0x7f,       //     LOGICAL_MAXIMUM (127)
    0x95, 0x02,       //     REPORT_COUNT (2)
    0x75, 0x08,       //     REPORT_SIZE (8)
    0x81, 0x06,       //     INPUT (Data,Var,Rel)
    0x05, 0x01,       //     USAGE_PAGE (Generic Desktop)
    0x09, 0x38,       //     USAGE (Wheel)
    0x15, 0x81,       //     LOGICAL_MINIMUM (-127)
    0x25, 0x7f,       //     LOGICAL_MAXIMUM (127)
    0x95, 0x01,       //     REPORT_COUNT (1)
    0x75, 0x08,       //     REPORT_SIZE (8)
    0x81, 0x06,       //     INPUT (Data,Var,Rel)
    0x05, 0x0c,       //     USAGE_PAGE (Consumer Devices)
    0x0a, 0x38, 0x02, //     USAGE (AC PAN)
    0x15, 0x81,       //     LOGICAL_MINIMUM (-127)
    0x25, 0x7f,       //     LOGICAL_MAXIMUM (127)
    0x95, 0x01,       //     REPORT_COUNT (1)
    0x75, 0x08,       //     REPORT_SIZE (8)
    0x81, 0x06,       //     INPUT (Data,Var,Rel)
    0xc0,             //     END_COLLECTION
    0xc0,             // END_COLLECTION

    0x05, 0x01,       // USAGE_PAGE (Generic Desktop)
    0x09, 0x80,       // USAGE (System Control)
    0xa1, 0x01,       // COLLECTION (Application)
    0x85, 0x03,       //   REPORT_ID (3)
    0x19, 0x01,       //   USAGE_MINIMUM (1)
    0x2a, 0xb7, 0x00, //   USAGE_MAXIMUM (0xb7)
    0x15, 0x01,       //   LOGICAL_MINIMUM (1)
    0x26, 0xb7, 0x00, //   LOGICAL_MAXIMUM (0xb7)
    0x95, 0x01,       //   REPORT_COUNT (1)
    0x75, 0x10,       //   REPORT_SIZE (16)
    0x81, 0x00,       //   INPUT (Data,Ary,Abs)
    0xc0,             // END_COLLECTION
    0x05, 0x0c,       // USAGE_PAGE (Consumer Devices)
    0x09, 0x01,       // USAGE (Consumer Control)
    0xa1, 0x01,       // COLLECTION (Application)
    0x85, 0x04,       //   REPORT_ID (4)
    0x19, 0x01,       //   USAGE_MINIMUM (0)
    0x2a, 0xa0, 0x02, //   USAGE_MAXIMUM (0x2a0)
    0x15, 0x01,       //   LOGICAL_MINIMUM (0)
    0x26, 0xa0, 0x02, //   LOGICAL_MAXIMUM (0x2a0)
    0x95, 0x01,       //   REPORT_COUNT (1)
    0x75, 0x10,       //   REPORT_SIZE (16)
    0x81, 0x00,       //   INPUT (Data,Ary,Abs)
    0xc0,             // END_COLLECTION
    0x05, 0x01,       // USAGE_PAGE (Generic Desktop)
    0x09, 0x06,       // USAGE (Keyboard)
    0xa1, 0x01,       // COLLECTION (Application)
    0x85, 0x06,       //   REPORT_ID (6)
    0x05, 0x07,       //   USAGE_PAGE (Keyboard)
    0x19, 0xe0,       //   USAGE_MINIMUM (Keyboard LeftControl)
    0x29, 0xe7,       //   USAGE_MAXIMUM (Keyboard Right GUI)
    0x15, 0x00,       //   LOGICAL_MINIMUM (0)
    0x25, 0x01,       //   LOGICAL_MAXIMUM (1)
    0x95, 0x08,       //   REPORT_COUNT (8)
    0x75, 0x01,       //   REPORT_SIZE (1)
    0x81, 0x02,       //   INPUT (Data,Var,Abs)
    0x05, 0x07,       //   USAGE_PAGE (Keyboard)
    0x19, 0x00,       //   USAGE_MINIMUM (0)
    0x29, 0xf0,       //   USAGE_MAXIMUM (240)
    0x15, 0x00,       //   LOGICAL_MINIMUM (0)
    0x25, 0x01,       //   LOGICAL_MAXIMUM (1)
    0x95, 0xf0,       //   REPORT_COUNT (240)
    0x75, 0x01,       //   REPORT_SIZE (1)
    0x81, 0x02,       //   INPUT (Data,Var,Abs)
    0xc0,             // END_COLLECTION
};

const unsigned char usbd_hid_0_report_descriptor_xinput[] = {
    0x05, 0x01,       // USAGE_PAGE (Generic Desktop)
    0x09, 0x06,       // USAGE (Keyboard)
    0xa1, 0x01,       // COLLECTION (Application)
    0x85, 0x01,       //   REPORT_ID (1)
    0x05, 0x07,       //   USAGE_PAGE (Keyboard)
    0x19, 0xe0,       //   USAGE_MINIMUM (Keyboard LeftControl)
    0x29, 0xe7,       //   USAGE_MAXIMUM (Keyboard Right GUI)
    0x15, 0x00,       //   LOGICAL_MINIMUM (0)
    0x25, 0x01,       //   LOGICAL_MAXIMUM (1)
    0x95, 0x08,       //   REPORT_COUNT (8)
    0x75, 0x01,       //   REPORT_SIZE (1)
    0x81, 0x02,       //   INPUT (Data,Var,Abs)
    0x95, 0x01,       //   REPORT_COUNT (1)
    0x75, 0x08,       //   REPORT_SIZE (8)
    0x81, 0x01,       //   INPUT (Cnst,Ary,Abs)
    0x05, 0x07,       //   USAGE_PAGE (Keyboard)
    0x19, 0x00,       //   USAGE_MINIMUM (0)
    0x2a, 0xff,0x00,       //   USAGE_MAXIMUM (239)
    0x15, 0x00,       //   LOGICAL_MINIMUM (0)
    0x26, 0xff,0x00,       //   LOGICAL_MAXIMUM (239)
    0x95, 0x06,       //   REPORT_COUNT (6)
    0x75, 0x08,       //   REPORT_SIZE (8)
    0x81, 0x00,       //   INPUT (Data,Ary,Abs)
    0x05, 0x08,       //   USAGE_PAGE (LEDs)
    0x19, 0x01,       //   USAGE_MINIMUM (Num Lock)
    0x29, 0x05,       //   USAGE_MAXIMUM (Kana)
    0x95, 0x05,       //   REPORT_COUNT (5)
    0x75, 0x01,       //   REPORT_SIZE (1)
    0x91, 0x02,       //   OUTPUT (Data,Var,Abs)
    0x95, 0x01,       //   REPORT_COUNT (1)
    0x75, 0x03,       //   REPORT_SIZE (3)
    0x91, 0x01,       //   OUTPUT (Cnst,Ary,Abs)
    0xc0,             // END_COLLECTION
    0x05, 0x01,       // USAGE_PAGE (Generic Desktop)
    0x09, 0x02,       // USAGE (Mouse)
    0xa1, 0x01,       // COLLECTION (Application)
    0x85, 0x02,       //   REPORT_ID (2)
    0x09, 0x01,       //   USAGE (Pointer)
    0xa1, 0x00,       //   COLLECTION (Physical)
    0x05, 0x09,       //     USAGE_PAGE (Button)
    0x19, 0x01,       //     USAGE_MINIMUM (Button 1)
    0x29, 0x08,       //     USAGE_MAXIMUM (Button 8)
    0x15, 0x00,       //     LOGICAL_MINIMUM (0)
    0x25, 0x01,       //     LOGICAL_MAXIMUM (1)
    0x95, 0x08,       //     REPORT_COUNT (8)
    0x75, 0x01,       //     REPORT_SIZE (1)
    0x81, 0x02,       //     INPUT (Data,Var,Abs)
    0x05, 0x01,       //     USAGE_PAGE (Generic Desktop)
    0x09, 0x30,       //     USAGE (X)
    0x09, 0x31,       //     USAGE (Y)
    0x15, 0x81,       //     LOGICAL_MINIMUM (-127)
    0x25, 0x7f,       //     LOGICAL_MAXIMUM (127)
    0x95, 0x02,       //     REPORT_COUNT (2)
    0x75, 0x08,       //     REPORT_SIZE (8)
    0x81, 0x06,       //     INPUT (Data,Var,Rel)
    0x05, 0x01,       //     USAGE_PAGE (Generic Desktop)
    0x09, 0x38,       //     USAGE (Wheel)
    0x15, 0x81,       //     LOGICAL_MINIMUM (-127)
    0x25, 0x7f,       //     LOGICAL_MAXIMUM (127)
    0x95, 0x01,       //     REPORT_COUNT (1)
    0x75, 0x08,       //     REPORT_SIZE (8)
    0x81, 0x06,       //     INPUT (Data,Var,Rel)
    0x05, 0x0c,       //     USAGE_PAGE (Consumer Devices)
    0x0a, 0x38, 0x02, //     USAGE (AC PAN)
    0x15, 0x81,       //     LOGICAL_MINIMUM (-127)
    0x25, 0x7f,       //     LOGICAL_MAXIMUM (127)
    0x95, 0x01,       //     REPORT_COUNT (1)
    0x75, 0x08,       //     REPORT_SIZE (8)
    0x81, 0x06,       //     INPUT (Data,Var,Rel)
    0xc0,             //     END_COLLECTION
    0xc0,             // END_COLLECTION

    0x05, 0x01,       // USAGE_PAGE (Generic Desktop)
    0x09, 0x80,       // USAGE (System Control)
    0xa1, 0x01,       // COLLECTION (Application)
    0x85, 0x03,       //   REPORT_ID (3)
    0x19, 0x01,       //   USAGE_MINIMUM (1)
    0x2a, 0xb7, 0x00, //   USAGE_MAXIMUM (0xb7)
    0x15, 0x01,       //   LOGICAL_MINIMUM (1)
    0x26, 0xb7, 0x00, //   LOGICAL_MAXIMUM (0xb7)
    0x95, 0x01,       //   REPORT_COUNT (1)
    0x75, 0x10,       //   REPORT_SIZE (16)
    0x81, 0x00,       //   INPUT (Data,Ary,Abs)
    0xc0,             // END_COLLECTION
    0x05, 0x0c,       // USAGE_PAGE (Consumer Devices)
    0x09, 0x01,       // USAGE (Consumer Control)
    0xa1, 0x01,       // COLLECTION (Application)
    0x85, 0x04,       //   REPORT_ID (4)
    0x19, 0x01,       //   USAGE_MINIMUM (0)
    0x2a, 0xa0, 0x02, //   USAGE_MAXIMUM (0x2a0)
    0x15, 0x01,       //   LOGICAL_MINIMUM (0)
    0x26, 0xa0, 0x02, //   LOGICAL_MAXIMUM (0x2a0)
    0x95, 0x01,       //   REPORT_COUNT (1)
    0x75, 0x10,       //   REPORT_SIZE (16)
    0x81, 0x00,       //   INPUT (Data,Ary,Abs)
    0xc0,             // END_COLLECTION
    0x05, 0x01,       // USAGE_PAGE (Generic Desktop)
    0x09, 0x06,       // USAGE (Keyboard)
    0xa1, 0x01,       // COLLECTION (Application)
    0x85, 0x06,       //   REPORT_ID (6)
    0x05, 0x07,       //   USAGE_PAGE (Keyboard)
    0x19, 0xe0,       //   USAGE_MINIMUM (Keyboard LeftControl)
    0x29, 0xe7,       //   USAGE_MAXIMUM (Keyboard Right GUI)
    0x15, 0x00,       //   LOGICAL_MINIMUM (0)
    0x25, 0x01,       //   LOGICAL_MAXIMUM (1)
    0x95, 0x08,       //   REPORT_COUNT (8)
    0x75, 0x01,       //   REPORT_SIZE (1)
    0x81, 0x02,       //   INPUT (Data,Var,Abs)
    0x05, 0x07,       //   USAGE_PAGE (Keyboard)
    0x19, 0x00,       //   USAGE_MINIMUM (0)
    0x29, 0xf0,       //   USAGE_MAXIMUM (240)
    0x15, 0x00,       //   LOGICAL_MINIMUM (0)
    0x25, 0x01,       //   LOGICAL_MAXIMUM (1)
    0x95, 0xf0,       //   REPORT_COUNT (240)
    0x75, 0x01,       //   REPORT_SIZE (1)
    0x81, 0x02,       //   INPUT (Data,Var,Abs)
    0xc0,             // END_COLLECTION
};

#ifdef JOYSTICK_ENABLE
/*!< USBD HID REPORT 2 Descriptor (Joystick) */
const unsigned char usbd_hid_2_report_descriptor[USBD_IF2_AL0_HID_JOYSTICK_REPORT_DESC_SIZE] = {
    0x05, 0x01,               // Usage Page (Generic Desktop)
    0x09, 0x04,               // Usage (Joystick)
    0xA1, 0x01,               // Collection (Application)
    0x85, REPORT_ID_JOYSTICK, //   Report ID
    0xA1, 0x00,               //   Collection (Physical)
#    if JOYSTICK_AXIS_COUNT > 0
    0x05, 0x01, //     Usage Page (Generic Desktop)
    0x09, 0x30, //     Usage (X)
#        if JOYSTICK_AXIS_COUNT > 1
    0x09, 0x31, //     Usage (Y)
#        endif
#        if JOYSTICK_AXIS_COUNT > 2
    0x09, 0x32, //     Usage (Z)
#        endif
#        if JOYSTICK_AXIS_COUNT > 3
    0x09, 0x33, //     Usage (Rx)
#        endif
#        if JOYSTICK_AXIS_COUNT > 4
    0x09, 0x34, //     Usage (Ry)
#        endif
#        if JOYSTICK_AXIS_COUNT > 5
    0x09, 0x35, //     Usage (Rz)
#        endif
#        if JOYSTICK_AXIS_RESOLUTION == 8
    0x15, -JOYSTICK_MAX_VALUE, //     Logical Minimum
    0x25, JOYSTICK_MAX_VALUE,  //     Logical Maximum
    0x95, JOYSTICK_AXIS_COUNT, //     Report Count
    0x75, 0x08,                //     Report Size (8)
#        else
    0x16, HID_VALUE_16(-JOYSTICK_MAX_VALUE), //     Logical Minimum
    0x26, HID_VALUE_16(JOYSTICK_MAX_VALUE),  //     Logical Maximum
    0x95, JOYSTICK_AXIS_COUNT,               //     Report Count
    0x75, 0x10,                              //     Report Size (16)
#        endif
    0x81, 0x02, //     Input (Data, Variable, Absolute)
#    endif
#    if JOYSTICK_BUTTON_COUNT > 0
    0x05, 0x09,                  //     Usage Page (Button)
    0x19, 0x01,                  //     Usage Minimum (Button 1)
    0x29, JOYSTICK_BUTTON_COUNT, //     Usage Maximum
    0x15, 0x00,                  //     Logical Minimum (0)
    0x25, 0x01,                  //     Logical Maximum (1)
    0x95, JOYSTICK_BUTTON_COUNT, //     Report Count
    0x75, 0x01,                  //     Report Size (1)
    0x81, 0x02,                  //     Input (Data, Variable, Absolute)
#        if (JOYSTICK_BUTTON_COUNT % 8) != 0
    0x95, 8 - (JOYSTICK_BUTTON_COUNT % 8), //     Report Count
    0x75, 0x01,                            //     Report Size (1)
    0x81, 0x03,                            //     Input (Constant)
#        endif
#    endif
    0xC0, //   End Collection
    0xC0, // End Collection
};
#endif

#include <stdint.h>

/*!< USBD HID REPORT 1 Descriptor */
const unsigned char usbd_hid_1_report_descriptor[USBD_IF1_AL0_HID_REPORT_DESC_SIZE] = {
    0x06, 0x60, 0xff, // USAGE_PAGE (Vendor Defined Page Raw)
    0x09, 0x61,       // USAGE (Raw Usage 0x61)
    0xa1, 0x01,       // COLLECTION (Application)
    0x09, 0x62,       //   USAGE (Raw Usage 0x62)
    0x15, 0x00,       //   LOGICAL_MINIMUM (0)
    0x26, 0xff, 0x00, //   LOGICAL_MAXIMUM (255)
    0x95, HID_RAW_USAGE_IN_SIZE,  //   REPORT_COUNT (HID_RAW_USAGE_IN_SIZE)
    0x75, 0x08,       //   REPORT_SIZE (8)
    0x81, 0x02,       //   INPUT (Data,Var,Abs)
    0x09, 0x63,       //   USAGE (Raw Usage 0x63)
    0x15, 0x00,       //   LOGICAL_MINIMUM (0)
    0x26, 0xff, 0x00, //   LOGICAL_MAXIMUM (255)
    0x95, HID_RAW_USAGE_OUT_SIZE, //   REPORT_COUNT (HID_RAW_USAGE_OUT_SIZE)
    0x75, 0x08,       //   REPORT_SIZE (8)
    0x91, 0x02,       //   OUTPUT (Data,Var,Abs)
    0xc0,             // END_COLLECTION
};

#ifdef SERIAL_NUMBER_USE_HARDWARE_ID
/**
 * @brief Fill both USB descriptor tables' serial-number string (index 3)
 *        with the hardware UUID rendered as a 32-character hex string.
 *
 * Must be called once before usbd_desc_register().
 */
void usb_serial_number_init(void) {
    static const uint8_t hex[] = "0123456789ABCDEF";
    hardware_id_t        id    = get_hardware_id();
    const uint8_t *      bytes = (const uint8_t *)id.data;
    uint8_t              len   = (id.length > sizeof(id.data)) ? (uint8_t)sizeof(id.data) : id.length;

    /* Locate String Descriptor 3 in the normal descriptor table.
     * Walk the flat descriptor buffer until we find the third STRING descriptor. */
    for (uint8_t pass = 0; pass < 2; pass++) {
        unsigned char *desc = pass ? usbd_descriptor_xinput : usbd_descriptor;
        uint8_t *       p   = desc;
        uint8_t         str_idx = 0;

        while (p[0] != 0U) {
            if (p[1] == 0x03) { /* USB_DESCRIPTOR_TYPE_STRING */
                str_idx++;
                if (str_idx == 4) {
                    /* Found SerialNumber string (the 4th STRING descriptor;
                     * the Language ID at index 0 is also type 0x03 and counts
                     * as the 1st). Header: p[0]=bLength, p[1]=bDescriptorType.
                     * Payload starts at p+2, interleaved with 0x00 bytes for UTF-16LE. */
                    uint8_t max_chars = (p[0] - 2) / 2; /* available 16-bit chars */
                    for (uint8_t i = 0; i < len && i < max_chars; i++) {
                        p[2 + i * 4 + 0] = hex[bytes[i] >> 4];
                        p[2 + i * 4 + 1] = 0;
                        p[2 + i * 4 + 2] = hex[bytes[i] & 0x0F];
                        p[2 + i * 4 + 3] = 0;
                    }
                    break; /* done with this table */
                }
            }
            p += p[0]; /* skip to next descriptor */
        }
    }
}
#endif /* SERIAL_NUMBER_USE_HARDWARE_ID */

/*******************************************************END OF FILE*************/
