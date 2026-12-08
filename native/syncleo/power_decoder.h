#ifndef HB_POWER_DECODER_H
#define HB_POWER_DECODER_H
#include <stddef.h>
/* Payload excludes command byte. Profile must be verified via discovery.
 * Return -1 for unknown or invalid values. Never infer watts. */
static inline int hb_program_power(unsigned device_type, const unsigned char *p, size_t n) {
    unsigned max;
    switch(device_type) {
    case 28: case 31: case 46: case 49: case 71: max=10; break;
    case 6: case 9: case 11: case 14: case 17: case 42: case 47: max=5; break;
    default: return -1;
    }
    if(!p || n<2 || p[0]!=0 || p[1]>max) return -1;
    return p[1];
}
/* Only profile 46 has explicitly verified action mapping in reference integration. */
static inline int hb_heating_active(unsigned device_type, int level) {
    return device_type==46 && level>=0 && level<=10 ? level>0 : -1;
}
#endif
