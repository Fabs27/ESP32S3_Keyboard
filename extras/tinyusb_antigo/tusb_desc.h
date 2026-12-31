#ifndef TUSB_DESC_H
#define TUSB_DESC_H

#include <tusb.h>

// Define o Report ID para o teclado
#define MY_REPORT_ID 1

// Callbacks obrigatórios do TinyUSB para HID
bool tud_hid_descriptor_cb(uint8_t instance, uint8_t** desc, uint16_t* desc_len);
uint8_t *tud_hid_descriptor_report_cb(uint8_t instance, uint16_t *length);

// Callbacks opcionais (montagem/desmontagem)
bool tud_hid_mount_cb(uint8_t instance, uint8_t desc_id, uint16_t itf_num);
void tud_hid_unmount_cb(uint8_t instance);

#endif /* TUSB_DESC_H */