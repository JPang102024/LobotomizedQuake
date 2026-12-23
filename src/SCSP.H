/* SCSP sound slots at 0x05b00000: 32 slots of 32 bytes (16 registers) */
typedef struct { short r[16]; } scsp_slot_t;
#define SCSP_SLOT ((volatile scsp_slot_t *)0x05b00000)
