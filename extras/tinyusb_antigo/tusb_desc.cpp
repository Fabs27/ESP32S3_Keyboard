#include "tusb_desc.h"

// Report Descriptor para Teclado
// Este é o layout padrão para um teclado com:
// - 1 Report ID
// - 8 bits de modificadores (Ctrl, Shift, Alt, GUI)
// - 1 byte reservado
// - 6 bytes para códigos de teclas (6K rollover)
static const uint8_t desc_hid_report[] = {
  0x05, 0x01,       // Usage Page (Generic Desktop)
  0x09, 0x06,       // Usage (Keyboard)
  0xA1, 0x01,       // Collection (Application)
  0x85, MY_REPORT_ID, // Report ID (1)
  0x05, 0x01,       // Usage Page (Generic Desktop)
  0x19, 0xE0,       // Usage Minimum (0xE0)
  0x29, 0xE7,       // Usage Maximum (0xE7)
  0x15, 0x00,       // Logical Minimum (0)
  0x25, 0x01,       // Logical Maximum (1)
  0x95, 0x08,       // Report Count (8)
  0x75, 0x01,       // Report Size (1)
  0x81, 0x02,       // Input (Data, Variable, Absolute)
  0x95, 0x01,       // Report Count (1)
  0x75, 0x08,       // Report Size (8)
  0x81, 0x01,       // Input (Constant)
  0x95, 0x05,       // Report Count (5)
  0x75, 0x01,       // Report Size (1)
  0x05, 0x0C,       // Usage Page (LEDs)
  0x19, 0x01,       // Usage Minimum (1)
  0x29, 0x05,       // Usage Maximum (5)
  0x91, 0x02,       // Output (Data, Variable, Absolute)
  0x95, 0x01,       // Report Count (1)
  0x75, 0x03,       // Report Size (3)
  0x91, 0x01,       // Output (Constant)
  0x95, 0x06,       // Report Count (6)
  0x75, 0x08,       // Report Size (8)
  0x15, 0x00,       // Logical Minimum (0)
  0x26, 0x65, 0x00, // Logical Maximum (101)
  0x05, 0x07,       // Usage Page (Keyboard/Keypad)
  0x19, 0x00,       // Usage Minimum (0)
  0x2A, 0x65, 0x00, // Usage Maximum (101)
  0x81, 0x00,       // Input (Data, Array)
  0xC0              // End Collection
};

// Descritor de Interface HID
// Este descritor diz ao host que este é um dispositivo HID
static const uint8_t desc_hid_interface[] = {
  0x09,             // bLength (9 bytes)
  0x04,             // bDescriptorType (Interface)
  0x00,             // bInterfaceNumber (0)
  0x00,             // bAlternateSetting (0)
  0x01,             // bNumEndpoints (1 endpoint IN)
  0x03,             // bInterfaceClass (HID)
  0x01,             // bInterfaceSubClass (Boot Interface)
  0x01,             // bInterfaceProtocol (Keyboard)
  0x00              // iInterface (No string)
};

// Descritor de Endpoint IN
// Este descritor define o endpoint IN para o teclado
static const uint8_t desc_hid_endpoint_in[] = {
  0x07,             // bLength (7 bytes)
  0x05,             // bDescriptorType (Endpoint)
  0x81,             // bEndpointAddress (Endpoint 1 IN)
  0x03,             // bmAttributes (Interrupt)
  0x08, 0x00,       // wMaxPacketSize (8 bytes)
  0x0A              // bInterval (10ms)
};

// Callback para retornar o descritor de report
uint8_t *tud_hid_descriptor_report_cb(uint8_t instance, uint16_t *length) {
  (void) instance;
  *length = sizeof(desc_hid_report);
  return (uint8_t *) desc_hid_report;
}

// Callback para retornar o descritor de interface HID
bool tud_hid_descriptor_cb(uint8_t instance, uint8_t** desc, uint16_t* desc_len) {
  (void) instance;
  
  // Retorna o descritor de interface HID
  *desc = (uint8_t*) desc_hid_interface;
  *desc_len = sizeof(desc_hid_interface);
  return true;
}

// Callback para montagem do HID
bool tud_hid_mount_cb(uint8_t instance, uint8_t desc_id, uint16_t itf_num) {
  (void) instance;
  (void) desc_id;
  (void) itf_num;
  return true;
}

// Callback para desmontagem do HID
void tud_hid_unmount_cb(uint8_t instance) {
  (void) instance;
}