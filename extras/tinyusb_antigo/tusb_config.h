#ifndef TUSB_CONFIG_H
#define TUSB_CONFIG_H

#ifdef __cplusplus
extern "C" {
#endif

// CFG TUD
#define CFG_TUD_ENABLED     1
#define CFG_TUD_MAX_ENDPOINTS 8

// CFG TUD HID
#define CFG_TUD_HID         1
#define CFG_TUD_HID_EPIN_SIZE 8
#define CFG_TUD_HID_EPOUT_SIZE 8

// CFG TUD MISC
#define CFG_TUD_CDC         0
#define CFG_TUD_MSC         0
#define CFG_TUD_MIDI        0
#define CFG_TUD_VENDOR      0

#ifdef __cplusplus
}
#endif

#endif /* TUSB_CONFIG_H */