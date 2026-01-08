// File: lcd_icons.c

#include "lcd_icons.h"
#include "LCD_FTI/lcd_7seg.h"

// Structure to define a single segment of an icon on the LCD
typedef struct {
    uint8_t seg_index;   // Logical index in the lcddata array
    uint8_t com_byte;    // 0 for COM1-8, 1 for COM9-16
    uint8_t com_bit;     // Bit position (0-7) to set/clear
} LcdIconSegment;

// --- Segment Definitions ---
// Naming Convention: SEG_PREFIX_OR_UNIT
// Comments show the icon's location on the datasheet (Physical SEG Pin / COM Pin)
// Hardware Mapping: seg_index 8 -> SEG 9, seg_index 9 -> SEG 26

// Prefixes
static const LcdIconSegment SEG_PREFIX_K_R1 = {8, 0, 1};  // "K" for Volts @ SEG 9 / COM 2
static const LcdIconSegment SEG_PREFIX_K_R3 = {8, 0, 4};  // "K" for Amps @ SEG 9 / COM 5
static const LcdIconSegment SEG_PREFIX_K_R5 = {8, 1, 4};  // "K" for Watts @ SEG 9 / COM 13
static const LcdIconSegment SEG_PREFIX_K_R2 = {9, 0, 3};  // "K" for VA @ SEG 26 / COM 4
static const LcdIconSegment SEG_PREFIX_K_R4 = {9, 0, 7};  // "K" for VAr @ SEG 26 / COM 8

// Units
static const LcdIconSegment SEG_UNIT_KVARH = {7, 1, 7}; // "KVarh" @ SEG 8 / COM 16
static const LcdIconSegment SEG_UNIT_VOLTS = {8, 0, 2}; // "Volts" @ SEG 9 / COM 3
static const LcdIconSegment SEG_UNIT_VA    = {8, 0, 3};    // "VA" @ SEG 9 / COM 4
static const LcdIconSegment SEG_UNIT_AMPS  = {8, 0, 5};    // "Amps" @ SEG 9 / COM 6
static const LcdIconSegment SEG_UNIT_VAR   = {8, 0, 6};   // "VAr" @ SEG 9 / COM 7
static const LcdIconSegment SEG_UNIT_PF    = {8, 0, 7};    // "P.F." @ SEG 9 / COM 8
static const LcdIconSegment SEG_UNIT_WATTS = {8, 1, 3}; // "Watts" @ SEG 9 / COM 12
static const LcdIconSegment SEG_UNIT_KWH   = {8, 1, 6}; // "KWh" @ SEG 8 / COM 15
static const LcdIconSegment SEG_UNIT_KVAH  = {8, 1, 7}; // "KVah" @ SEG 8 / COM 16
static const LcdIconSegment SEG_UNIT_HZ    = {9, 1, 7};    // "Hz" @ SEG 26 / COM 16

static const LcdIconSegment SEG_DATETIME     = {5,  0, 0}; // SEG 6  / COM 1
static const LcdIconSegment SEG_BATTERY      = {5,  0, 2}; // SEG 6  / COM 3
static const LcdIconSegment SEG_DEMAND       = {5,  0, 3}; // SEG 6  / COM 4
static const LcdIconSegment SEG_MAX          = {5,  0, 5}; // SEG 6  / COM 6
static const LcdIconSegment SEG_TOTAL        = {6,  0, 0}; // SEG 7  / COM 1
static const LcdIconSegment SEG_MAINS        = {6,  0, 2}; // SEG 7  / COM 3
static const LcdIconSegment SEG_MIN          = {6,  0, 3}; // SEG 7  / COM 4
static const LcdIconSegment SEG_EXPORT       = {7,  0, 0}; // SEG 8  / COM 1
static const LcdIconSegment SEG_IMPORT       = {7,  0, 2}; // SEG 8  / COM 3
static const LcdIconSegment SEG_GENERATOR    = {7,  0, 3}; // SEG 8  / COM 4
static const LcdIconSegment SEG_SETUP        = {17, 0, 0}; // SEG 34 / COM 1
static const LcdIconSegment SEG_ROW1_MINUS   = {17, 0, 1}; // SEG 34 / COM 2
static const LcdIconSegment SEG_PHASE_A      = {17, 0, 2}; // SEG 34 / COM 3
static const LcdIconSegment SEG_ID           = {17, 0, 3}; // SEG 34 / COM 4
static const LcdIconSegment SEG_ROW2_MINUS   = {17, 0, 4}; // SEG 34 / COM 5
static const LcdIconSegment SEG_PHASE_B      = {17, 0, 5}; // SEG 34 / COM 6
static const LcdIconSegment SEG_LINE         = {17, 0, 6}; // SEG 34 / COM 7
static const LcdIconSegment SEG_INDUCTIVE    = {17, 0, 7}; // SEG 34 / COM 8
static const LcdIconSegment SEG_CAPACITIVE   = {17, 1, 0}; // SEG 34 / COM 9
static const LcdIconSegment SEG_ROW3_MINUS   = {17, 1, 1}; // SEG 34 / COM 10
static const LcdIconSegment SEG_PHASE_C      = {17, 1, 2}; // SEG 34 / COM 11
static const LcdIconSegment SEG_SIGMA        = {17, 1, 3}; // SEG 34 / COM 12
static const LcdIconSegment SEG_AVG          = {17, 1, 4}; // SEG 34 / COM 13
static const LcdIconSegment SEG_ROW4_MINUS   = {17, 1, 5}; // SEG 34 / COM 14
static const LcdIconSegment SEG_NEUTRAL      = {17, 1, 6}; // SEG 34 / COM 15

// Special Multi-Segment Icons
static const LcdIconSegment SEG_THD_1 = {8, 1, 0}; // "I" @ SEG 9 / COM 9
static const LcdIconSegment SEG_THD_2 = {8, 1, 1}; // "V" @ SEG 9 / COM 10
static const LcdIconSegment SEG_THD_3 = {8, 1, 2}; // "%" @ SEG 9 / COM 11
static const LcdIconSegment SEG_THD_4 = {9, 1, 3}; // THD @ SEG 26 / COM 12

// --- Icon Composition Arrays (for icons made of multiple parts) ---
static const LcdIconSegment* const KVOLTS_COMBO[] = {&SEG_PREFIX_K_R1, &SEG_UNIT_VOLTS};
static const LcdIconSegment* const KVA_COMBO[] = {&SEG_PREFIX_K_R2, &SEG_UNIT_VA};
static const LcdIconSegment* const KAMPS_COMBO[] = {&SEG_PREFIX_K_R3, &SEG_UNIT_AMPS};
static const LcdIconSegment* const KVAR_COMBO[] = {&SEG_PREFIX_K_R4, &SEG_UNIT_VAR};
static const LcdIconSegment* const KWATTS_COMBO[] = {&SEG_PREFIX_K_R5, &SEG_UNIT_WATTS};
static const LcdIconSegment* const THD_COMBO[] = {&SEG_THD_3, &SEG_THD_4};
static const LcdIconSegment* const THD_VOLTAGE_COMBO[] = {&SEG_THD_2, &SEG_THD_3, &SEG_THD_4}; // V + % + THD
static const LcdIconSegment* const THD_CURRENT_COMBO[] = {&SEG_THD_1, &SEG_THD_3, &SEG_THD_4}; // I + % + THD

// Indicator I1% Segments
static const LcdIconSegment SEG_I1_25 = {2, 0, 7}; // 25% bar for Phase 1
static const LcdIconSegment SEG_I1_50 = {1, 0, 6}; // 50% bar for Phase 1
static const LcdIconSegment SEG_I1_75 = {1, 0, 4}; // 75% bar for Phase 1
static const LcdIconSegment SEG_I1_100 = {0, 0, 2}; // 100% bar for Phase 1

// Indicator I2% Segments
static const LcdIconSegment SEG_I2_25 = {4, 0, 5}; // 25% bar for Phase 2
static const LcdIconSegment SEG_I2_50 = {4, 0, 7}; // 50% bar for Phase 2
static const LcdIconSegment SEG_I2_75 = {3, 0, 6}; // 50% bar for Phase 2
static const LcdIconSegment SEG_I2_100 = {3, 0, 4}; // 50% bar for Phase 2

// Indicator I3% Segments
static const LcdIconSegment SEG_I3_25 = {5, 0, 7}; // 25% bar for Phase 3
static const LcdIconSegment SEG_I3_50 = {6, 0, 6}; // 50% bar for Phase 3
static const LcdIconSegment SEG_I3_75 = {6, 0, 4}; // 50% bar for Phase 3
static const LcdIconSegment SEG_I3_100 = {7, 0, 5}; // 50% bar for Phase 3

// --- Current Load Indicator TEXT ICONS ---
static const LcdIconSegment SEG_TEXT_I1_PERCENT = {2, 0, 6}; // Mapped from Pin 48
static const LcdIconSegment SEG_TEXT_I2_PERCENT = {4, 0, 4}; // Mapped from Pin 58
static const LcdIconSegment SEG_TEXT_I3_PERCENT = {5, 0, 6}; // Mapped from Pin 68

// Helper structure for the master map
typedef struct {
    const LcdIconSegment* const* segments;
    uint8_t num_segments;
} AnnunciatorInfo;

// The master lookup table, indexed by the AnnunciatorID enum
static const AnnunciatorInfo ICON_MAP[NUM_ANNUNCIATORS] = {
    // Row 1 Units
    [ANN_VOLTS] = {(const LcdIconSegment* const[]){&SEG_UNIT_VOLTS}, 1},
    [ANN_KVOLTS] = {KVOLTS_COMBO, 2},
    [ANN_VA] = {(const LcdIconSegment* const[]){&SEG_UNIT_VA}, 1},
    [ANN_KVA] = {KVA_COMBO, 2},
    // Row 2 Units
    [ANN_AMPS] = {(const LcdIconSegment* const[]){&SEG_UNIT_AMPS}, 1},
    [ANN_KAMPS] = {KAMPS_COMBO, 2},
    [ANN_VAR] = {(const LcdIconSegment* const[]){&SEG_UNIT_VAR}, 1},
    [ANN_KVAR] = {KVAR_COMBO, 2},
    // Row 3 Units
    [ANN_PF] = {(const LcdIconSegment* const[]){&SEG_UNIT_PF}, 1},
    [ANN_THD] = {(const LcdIconSegment* const[]){&SEG_THD_3}, 1},
    [ANN_THD_COMBO] = {THD_COMBO, 2},
    [ANN_THD_VOLTAGE] = {THD_VOLTAGE_COMBO, 3},
    [ANN_THD_CURRENT] = {THD_CURRENT_COMBO, 3},
    // Row 4 Units
    [ANN_WATTS] = {(const LcdIconSegment* const[]){&SEG_UNIT_WATTS}, 1},
    [ANN_KWATTS] = {KWATTS_COMBO, 2},
    [ANN_HZ] = {(const LcdIconSegment* const[]){&SEG_UNIT_HZ}, 1},
    // Row 5 Units
    [ANN_KWH] =   {(const LcdIconSegment* const[]){&SEG_UNIT_KWH}, 1},
    [ANN_KVAH] =  {(const LcdIconSegment* const[]){&SEG_UNIT_KVAH}, 1},
    [ANN_KVARH] = {(const LcdIconSegment* const[]){&SEG_UNIT_KVARH}, 1},
    [ANN_INDUCTIVE] = {(const LcdIconSegment* const[]){&SEG_INDUCTIVE}, 1},
    [ANN_CAPACITIVE] = {(const LcdIconSegment* const[]){&SEG_CAPACITIVE}, 1},
    // Misc Icons
    [ANN_PHASE_A] = {(const LcdIconSegment* const[]){&SEG_PHASE_A}, 1},
    [ANN_PHASE_B] = {(const LcdIconSegment* const[]){&SEG_PHASE_B}, 1},
    [ANN_PHASE_C] = {(const LcdIconSegment* const[]){&SEG_PHASE_C}, 1},
    [ANN_LINE]    = {(const LcdIconSegment* const[]){&SEG_LINE}, 1},
    [ANN_AVG]     = {(const LcdIconSegment* const[]){&SEG_AVG}, 1},
    [ANN_DEMAND]  = {(const LcdIconSegment* const[]){&SEG_DEMAND}, 1},
    [ANN_MAX]     = {(const LcdIconSegment* const[]){&SEG_MAX}, 1},
    [ANN_MIN]     = {(const LcdIconSegment* const[]){&SEG_MIN}, 1},
    [ANN_IMPORT]  = {(const LcdIconSegment* const[]){&SEG_IMPORT}, 1},
    [ANN_EXPORT]  = {(const LcdIconSegment* const[]){&SEG_EXPORT}, 1},
    [ANN_TOTAL]   = {(const LcdIconSegment* const[]){&SEG_TOTAL}, 1},
    [ANN_MAINS]   = {(const LcdIconSegment* const[]){&SEG_MAINS}, 1},
    [ANN_GENERATOR] = {(const LcdIconSegment* const[]){&SEG_GENERATOR}, 1},
    [ANN_BATTERY] = {(const LcdIconSegment* const[]){&SEG_BATTERY}, 1},
    [ANN_DATETIME]= {(const LcdIconSegment* const[]){&SEG_DATETIME}, 1},
    [ANN_NEUTRAL] = {(const LcdIconSegment* const[]){&SEG_NEUTRAL}, 1},
    [ANN_I1_25] = {(const LcdIconSegment* const[]){&SEG_I1_25}, 1},
    [ANN_I1_50] = {(const LcdIconSegment* const[]){&SEG_I1_50}, 1},
    [ANN_I1_75] = {(const LcdIconSegment* const[]){&SEG_I1_75}, 1},
    [ANN_I1_100] = {(const LcdIconSegment* const[]){&SEG_I1_100}, 1},
    [ANN_I2_25] = {(const LcdIconSegment* const[]){&SEG_I2_25}, 1},
    [ANN_I2_50] = {(const LcdIconSegment* const[]){&SEG_I2_50}, 1},
    [ANN_I2_75] = {(const LcdIconSegment* const[]){&SEG_I2_75}, 1},
    [ANN_I2_100] = {(const LcdIconSegment* const[]){&SEG_I2_100}, 1},
    [ANN_I3_25] = {(const LcdIconSegment* const[]){&SEG_I3_25}, 1},
    [ANN_I3_50] = {(const LcdIconSegment* const[]){&SEG_I3_50}, 1},
    [ANN_I3_75] = {(const LcdIconSegment* const[]){&SEG_I3_75}, 1},
    [ANN_I3_100] = {(const LcdIconSegment* const[]){&SEG_I3_100}, 1},
    // --- MAPPINGS FOR INDICATOR TEXT ---
    [ANN_I1_PERCENT] = {(const LcdIconSegment* const[]){&SEG_TEXT_I1_PERCENT}, 1},
    [ANN_I2_PERCENT] = {(const LcdIconSegment* const[]){&SEG_TEXT_I2_PERCENT}, 1},
    [ANN_I3_PERCENT] = {(const LcdIconSegment* const[]){&SEG_TEXT_I3_PERCENT}, 1},
};

void LCD_Icon_SetState(AnnunciatorID icon, bool state) {
    // Ensure the icon ID is valid
    if (icon >= NUM_ANNUNCIATORS) {
        return;
    }
    const AnnunciatorInfo* info = &ICON_MAP[icon];
    if (!info->segments) { // Check for uninitialized entries
        return;
    }
    // Iterate through all segments that make up the icon
    for (uint8_t i = 0; i < info->num_segments; i++) {
        const LcdIconSegment* seg = info->segments[i];
        if (state) { // Turn the bit ON
            lcddata[seg->seg_index][seg->com_byte] |= (1 << seg->com_bit);
        } else { // Turn the bit OFF
            lcddata[seg->seg_index][seg->com_byte] &= ~(1 << seg->com_bit);
        }
    }
}