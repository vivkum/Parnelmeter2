//===================================================================
#include "definitions.h"
#include "peripheral/systick/plib_systick.h"
#include <stdint.h>
#include "AT90E_xx.h"
#include "meter_math/meter_math.h"

#define DEBUG_AFE

/*
//#define	AFE90E2x_cmd_reg_E2_NumMax	(16+12)
const	AFE_CMD_REG_E2Adr_Str	afe90e2x_cmd_reg_e2adr_tbl[AFE90E2x_cmd_reg_E2_NumMax] =
{
    {0xD002,	FuncEn,			E2_AT90E2x_FunEn},
    {0xD003,	SagTH,			E2_AT90E2x_SagTTH},
    {0xD004,	SmallPMod,		E2_AT90E2x_SmallPMod},
    {0xD020,	CalStart,		E2_AT90E2x_CalStart},
    {0xD021,	PLconstH,		E2_AT90E2x_PLConstH},
    {0xD022,	PLcosntL,		E2_AT90E2x_PLConstL},
    {0xD023,	Lgain,			E2_AT90E2x_LGain},
    {0xD024,	Lphi,			E2_AT90E2x_LPhi},
    {0xD025,	Ngain,			E2_AT90E2x_NGain},
    {0xD026,	Nphi,			E2_AT90E2x_NPhi},
    {0xD027,	PStartTH,		E2_AT90E2x_PStartTH},
    {0xD028,	PNolTH,			E2_AT90E2x_PNolTH},
    {0xD029,	QStartTH,		E2_AT90E2x_QStartTH},
    {0xD02A,	QNolTH,			E2_AT90E2x_QNolTH},
    {0xD02B,	MMode,			E2_AT90E2x_MMode},
    {0xD02C,	CS1,			E2_AT90E2x_CS1},
    {0xD030,	AdjStart,		E2_AT90E2x_AdjStart},
    {0xD031,	Ugain,			E2_AT90E2x_Ugain},
    {0xD032,	IgainL,			E2_AT90E2x_IgainL},
    {0xD033,	IgainN,			E2_AT90E2x_IgainN},
    {0xD034,	Uoffset,		E2_AT90E2x_Uoffset},
    {0xD035,	IoffsetL,		E2_AT90E2x_IoffsetL},
    {0xD036,	IoffsetN,		E2_AT90E2x_IoffsetN},
    {0xD037,	PoffsetL,		E2_AT90E2x_PoffsetL},
    {0xD039,	PoffsetN,		E2_AT90E2x_PoffsetN},
    {0xD038,	QoffsetL,		E2_AT90E2x_QoffsetL},
    {0xD03A,	QoffsetN,		E2_AT90E2x_QoffsetN},
    {0xD03B,	CS2,			E2_AT90E2x_CS2}
};
//#define	AFE90E3x_cmd_reg_E2_NumMax	(8*16+14)
const	AFE_CMD_REG_E2Adr_Str	afe90e3x_cmd_reg_e2adr_tbl[AFE90E3x_cmd_reg_E2_NumMax] =
{
    {0xD000,	0x00,			E2_AT90E3x_000_Register},
    {0xD001,	0x01,			E2_AT90E3x_001_Register},
    {0xD002,	0x02,			E2_AT90E3x_002_Register},
    {0xD003,	0x03,			E2_AT90E3x_003_Register},
    {0xD004,	0x04,			E2_AT90E3x_004_Register},
    {0xD005,	0x05,			E2_AT90E3x_005_Register},
    {0xD006,	0x06,			E2_AT90E3x_006_Register},
    {0xD007,	0x07,			E2_AT90E3x_007_Register},
    {0xD008,	0x08,			E2_AT90E3x_008_Register},
    {0xD009,	0x09,			E2_AT90E3x_009_Register},
    {0xD00A,	0x0A,			E2_AT90E3x_00A_Register},
    {0xD00B,	0x0B,			E2_AT90E3x_00B_Register},
    {0xD00C,	0x0C,			E2_AT90E3x_00C_Register},
    {0xD00D,	0x0D,			E2_AT90E3x_00D_Register},
    {0xD00E,	0x0E,			E2_AT90E3x_00E_Register},
    {0xD00F,	0x0F,			E2_AT90E3x_00F_Register},

    {0xD010,	0x10,			E2_AT90E3x_010_Register},
    {0xD011,	0x11,			E2_AT90E3x_011_Register},
    {0xD012,	0x12,			E2_AT90E3x_012_Register},
    {0xD013,	0x13,			E2_AT90E3x_013_Register},
    {0xD014,	0x14,			E2_AT90E3x_014_Register},
    {0xD015,	0x15,			E2_AT90E3x_015_Register},
    {0xD016,	0x16,			E2_AT90E3x_016_Register},
    {0xD017,	0x17,			E2_AT90E3x_017_Register},
    {0xD018,	0x18,			E2_AT90E3x_018_Register},
    {0xD019,	0x19,			E2_AT90E3x_019_Register},
    {0xD01A,	0x1A,			E2_AT90E3x_01A_Register},
    {0xD01B,	0x1B,			E2_AT90E3x_01B_Register},
    {0xD01C,	0x1C,			E2_AT90E3x_01C_Register},
    {0xD01D,	0x1D,			E2_AT90E3x_01D_Register},
    {0xD01E,	0x1E,			E2_AT90E3x_01E_Register},
    {0xD01F,	0x1F,			E2_AT90E3x_01F_Register},

    {0xD020,	0x20,			E2_AT90E3x_020_Register},
    {0xD021,	0x21,			E2_AT90E3x_021_Register},
    {0xD022,	0x22,			E2_AT90E3x_022_Register},
    {0xD023,	0x23,			E2_AT90E3x_023_Register},
    {0xD024,	0x24,			E2_AT90E3x_024_Register},
    {0xD025,	0x25,			E2_AT90E3x_025_Register},
    {0xD026,	0x26,			E2_AT90E3x_026_Register},
    {0xD027,	0x27,			E2_AT90E3x_027_Register},
    {0xD028,	0x28,			E2_AT90E3x_028_Register},
    {0xD029,	0x29,			E2_AT90E3x_029_Register},
    {0xD02A,	0x2A,			E2_AT90E3x_02A_Register},
    {0xD02B,	0x2B,			E2_AT90E3x_02B_Register},
    {0xD02C,	0x2C,			E2_AT90E3x_02C_Register},
    {0xD02D,	0x2D,			E2_AT90E3x_02D_Register},
    {0xD02E,	0x2E,			E2_AT90E3x_02E_Register},
    {0xD02F,	0x2F,			E2_AT90E3x_02F_Register},

    {0xD030,	0x30,			E2_AT90E3x_030_Register},
    {0xD031,	0x31,			E2_AT90E3x_031_Register},
    {0xD032,	0x32,			E2_AT90E3x_032_Register},
    {0xD033,	0x33,			E2_AT90E3x_033_Register},
    {0xD034,	0x34,			E2_AT90E3x_034_Register},
    {0xD035,	0x35,			E2_AT90E3x_035_Register},
    {0xD036,	0x36,			E2_AT90E3x_036_Register},
    {0xD037,	0x37,			E2_AT90E3x_037_Register},
    {0xD038,	0x38,			E2_AT90E3x_038_Register},
    {0xD039,	0x39,			E2_AT90E3x_039_Register},
    {0xD03A,	0x3A,			E2_AT90E3x_03A_Register},
    {0xD03B,	0x3B,			E2_AT90E3x_03B_Register},
    {0xD03C,	0x3C,			E2_AT90E3x_03C_Register},
    {0xD03D,	0x3D,			E2_AT90E3x_03D_Register},
    {0xD03E,	0x3E,			E2_AT90E3x_03E_Register},
    {0xD03F,	0x3F,			E2_AT90E3x_03F_Register},

    {0xD040,	0x40,			E2_AT90E3x_040_Register},
    {0xD041,	0x41,			E2_AT90E3x_041_Register},
    {0xD042,	0x42,			E2_AT90E3x_042_Register},
    {0xD043,	0x43,			E2_AT90E3x_043_Register},
    {0xD044,	0x44,			E2_AT90E3x_044_Register},
    {0xD045,	0x45,			E2_AT90E3x_045_Register},
    {0xD046,	0x46,			E2_AT90E3x_046_Register},
    {0xD047,	0x47,			E2_AT90E3x_047_Register},
    {0xD048,	0x48,			E2_AT90E3x_048_Register},
    {0xD049,	0x49,			E2_AT90E3x_049_Register},
    {0xD04A,	0x4A,			E2_AT90E3x_04A_Register},
    {0xD04B,	0x4B,			E2_AT90E3x_04B_Register},
    {0xD04C,	0x4C,			E2_AT90E3x_04C_Register},
    {0xD04D,	0x4D,			E2_AT90E3x_04D_Register},
    {0xD04E,	0x4E,			E2_AT90E3x_04E_Register},
    {0xD04F,	0x4F,			E2_AT90E3x_04F_Register},

    {0xD050,	0x50,			E2_AT90E3x_050_Register},
    {0xD051,	0x51,			E2_AT90E3x_051_Register},
    {0xD052,	0x52,			E2_AT90E3x_052_Register},
    {0xD053,	0x53,			E2_AT90E3x_053_Register},
    {0xD054,	0x54,			E2_AT90E3x_054_Register},
    {0xD055,	0x55,			E2_AT90E3x_055_Register},
    {0xD056,	0x56,			E2_AT90E3x_056_Register},
    {0xD057,	0x57,			E2_AT90E3x_057_Register},
    {0xD058,	0x58,			E2_AT90E3x_058_Register},
    {0xD059,	0x59,			E2_AT90E3x_059_Register},
    {0xD05A,	0x5A,			E2_AT90E3x_05A_Register},
    {0xD05B,	0x5B,			E2_AT90E3x_05B_Register},
    {0xD05C,	0x5C,			E2_AT90E3x_05C_Register},
    {0xD05D,	0x5D,			E2_AT90E3x_05D_Register},
    {0xD05E,	0x5E,			E2_AT90E3x_05E_Register},
    {0xD05F,	0x5F,			E2_AT90E3x_05F_Register},

    {0xD060,	0x60,			E2_AT90E3x_060_Register},
    {0xD061,	0x61,			E2_AT90E3x_061_Register},
    {0xD062,	0x62,			E2_AT90E3x_062_Register},
    {0xD063,	0x63,			E2_AT90E3x_063_Register},
    {0xD064,	0x64,			E2_AT90E3x_064_Register},
    {0xD065,	0x65,			E2_AT90E3x_065_Register},
    {0xD066,	0x66,			E2_AT90E3x_066_Register},
    {0xD067,	0x67,			E2_AT90E3x_067_Register},
    {0xD068,	0x68,			E2_AT90E3x_068_Register},
    {0xD069,	0x69,			E2_AT90E3x_069_Register},
    {0xD06A,	0x6A,			E2_AT90E3x_06A_Register},
    {0xD06B,	0x6B,			E2_AT90E3x_06B_Register},
    {0xD06C,	0x6C,			E2_AT90E3x_06C_Register},
    {0xD06D,	0x6D,			E2_AT90E3x_06D_Register},
    {0xD06E,	0x6E,			E2_AT90E3x_06E_Register},
    {0xD06F,	0x6F,			E2_AT90E3x_06F_Register},

    {0xD070,	0x70,			E2_AT90E3x_070_Register},
    {0xD071,	0x71,			E2_AT90E3x_071_Register},
    {0xD072,	0x72,			E2_AT90E3x_072_Register},
    {0xD073,	0x73,			E2_AT90E3x_073_Register},
    {0xD074,	0x74,			E2_AT90E3x_074_Register},
    {0xD075,	0x75,			E2_AT90E3x_075_Register},
    {0xD076,	0x76,			E2_AT90E3x_076_Register},
    {0xD077,	0x77,			E2_AT90E3x_077_Register},
    {0xD078,	0x78,			E2_AT90E3x_078_Register},
    {0xD079,	0x79,			E2_AT90E3x_079_Register},
    {0xD07A,	0x7A,			E2_AT90E3x_07A_Register},
    {0xD07B,	0x7B,			E2_AT90E3x_07B_Register},
    {0xD07C,	0x7C,			E2_AT90E3x_07C_Register},
    {0xD07D,	0x7D,			E2_AT90E3x_07D_Register},
    {0xD07E,	0x7E,			E2_AT90E3x_07E_Register},
    {0xD07F,	0x7F,			E2_AT90E3x_07F_Register},

    {0xD800,	P3_BGCurveK,		E2_AT90E3x_800_Register},
    {0xD802,	P3_TEMP_COMP_GAIN,	E2_AT90E3x_802_Register},
    {0xD803,	P3_TEMP_COMP_REF,	E2_AT90E3x_803_Register},
    {0xD804,	P3_PMIGainA,		E2_AT90E3x_804_Register},
    {0xD805,	P3_PMIGainB,		E2_AT90E3x_805_Register},
    {0xD806,	P3_PMIGainC,        E2_AT90E3x_806_Register},
    {0xD808,	P3_BG_TEMP_P12,     E2_AT90E3x_808_Register},
    {0xD809,	P3_BG_TEMP_P34,		E2_AT90E3x_809_Register},
    {0xD80A,	P3_BG_TEMP_P56,		E2_AT90E3x_80A_Register},
    {0xD80B,	P3_BG_TEMP_P78,		E2_AT90E3x_80B_Register},
    {0xD80C,	P3_BG_TEMP_N12,		E2_AT90E3x_80C_Register},
    {0xD80D,	P3_BG_TEMP_N34,		E2_AT90E3x_80D_Register},
    {0xD80E,	P3_BG_TEMP_N56,		E2_AT90E3x_80E_Register},
    {0xD80F,	P3_BG_TEMP_N78,		E2_AT90E3x_80F_Register}
};*/
//#define	AFE90E3x_config_reg_NumMax (20)
const	uint16_t	afe90e3x_config_reg_adr_tbl[AFE90E3x_config_reg_NumMax]=
{	
	P3_FuncEn0,		
	P3_FuncEn1,		
	P3_ZXConfig,	
	P3_SagTh,		
	P3_PhaseLossTh,	
	P3_INWarnTh0,	
	P3_INWarnTh1,	
	P3_THDNUTh,		
	P3_THDNITh,		
	P3_DMACtrl,		
	P3_DetectCtrl,	
	P3_DetectThA,	
	P3_DetectThB,	
	P3_DetectThC,	
	P3_PMOffsetA,	
	P3_PMOffsetB,	
	P3_PMOffsetC,	
	P3_PMPGA,		
	P3_PMconfig,	
	P3_PMAvgSamples	
};
//#define	AFE90E3x_modify_reg_NumMax (11+13+7+15)
const	uint16_t	afe90e3x_modify_reg_adr_tbl[AFE90E3x_modify_reg_NumMax]=
{	
	P3_ConfigStart,	
	P3_PLConstH,	
	P3_PLConstL,	
	P3_MMode0,		
	P3_MMode1,		
	P3_PStartTh,	
	P3_QStartTh,	
	P3_SStartTh,	
	P3_PPhaseTh,	
	P3_QPhaseTh,	
	P3_SPhaseTh,	
		
	P3_CalStart,	
	P3_POffsetA,	
	P3_QOffsetA,	
	P3_POffsetB,	
	P3_QOffsetB,	
	P3_POffsetC,	
	P3_QOffsetC,	
	P3_PQGainA,		
	P3_PhiA,		
	P3_PQGainB,		
	P3_PhiB,		
	P3_PQGainC,		
	P3_PhiC,		
	
	P3_HarmStart,	
	P3_POffsetAF,	
	P3_POffsetBF,	
	P3_POffsetCF,	
	P3_PGainAF,		
	P3_PGainBF,		
	P3_PGainCF,		
	
	P3_AdjStart,	
	P3_UGainA,		
	P3_IGainA,		
	P3_UOffsetA,	
	P3_IOffsetA,	
	P3_UGainB,		
	P3_IGainB,		
	P3_UOffsetB,	
	P3_IOffsetB,	
	P3_UGainC,		
	P3_IGainC,		
	P3_UOffsetC,	
	P3_IOffsetC,	
	P3_IGainN,		
	P3_IOffsetN		
};

//---------------------------------------------------------
AFE_Str		VAFE;
AFE_MODIFY_Str	VAFE_MODIFY;
volatile uint8_t SPI_trx_done=0;
//=========================================================
//decription	::	AFE DMA is enable
//function		::	AFE_DMA_ENABLE
//Input			::	none
//Output		::	AFE_DMA=1
//call			::	none
//effect		::	none
//=========================================================
void	AFE_DMA_ENABLE( void )
{
    //VIVI -> DMA IS LOW ON HW, 
    //AFE_DMA_High();
}
//=========================================================
//decription	::	AFE DMA is disable
//function		::	AFE_DMA_DISABLE
//Input			::	none
//Output		::	AFE_DMA=0
//call			::	none
//effect		::	none
//=========================================================
void	AFE_DMA_DISABLE( void )
{
    //VIVI -> DMA IS LOW ON HW, 
    //AFE_DMA_Low();
}
//=========================================================
//decription	::	AFE is nomal mode
//function		::	AFE_Normal_MODE
//Input			::	none
//Output		::	AFE_PM1 =1 ,AFE_PM0 =1
//call			::	none
//effect		::	none
//=========================================================
void	AFE_Normal_MODE( void )
{
    MTR_PM1_Set();
    MTR_PM0_Set();
}
//=========================================================
//decription	::	AFE is patial mode
//function		::	AFE_Patial_MODE
//Input			::	none
//Output		::	AFE_PM1 =1 ,AFE_PM0 =0
//call			::	none
//effect		::	none
//=========================================================
void	AFE_Patial_MODE( void )
{
    MTR_PM1_Set();
    MTR_PM0_Clear();
}
//=========================================================
//decription	::	AFE is Detect mode
//function		::	AFE_Detect_MODE
//Input			::	none
//Output		::	AFE_PM1 =0 ,AFE_PM0 =1
//call			::	none
//effect		::	none
//=========================================================
void	AFE_Detect_MODE( void )
{
    MTR_PM1_Clear();
    MTR_PM0_Set();

}
//=========================================================
//decription	::	AFE is Idle mode
//function		::	AFE_Idle_MODE
//Input			::	none
//Output		::	AFE_PM1 =0 ,AFE_PM0 =0
//call			::	none
//effect		::	none
//=========================================================
void	AFE_Idle_MODE( void )
{
    MTR_PM1_Clear();
    MTR_PM0_Clear();
}
//=========================================================
//decription	::	set AFE mode
//function		::	SET_AFE_MODE
//Input			::	mode
//Output		::
//call			::	none
//effect		::	none
//=========================================================
void	SET_AFE_MODE( AFE_MODE mode )
{
    VAFE.runmode = mode;
    switch ( mode )
    {
        case	Idle_Mode:
        {
            AFE_Idle_MODE();
        }
        break;
        case	Detect_Mode:
        {
            AFE_Detect_MODE();
        }
        break;
        case	Patial_Mode:
        {
            AFE_Patial_MODE();
        }
        break;
        case	Nomal_Mode:
        default:
        {
            AFE_Normal_MODE();
        }
        break;
    }
}

//=========================================================
//decription	::	AFE CS is enable
//function		::	AFE_CS_ENABLE
//Input			::	none
//Output		::	AFE_CS=0
//call			::	none
//effect		::	none
//=========================================================
void	AFE_CS_ENABLE( void )
{
    CS_ATM90E36_Clear();
    
}
//=========================================================
//decription	::	AFE CS is disable
//function		::	AFE_CS_DISABLE
//Input			::	none
//Output		::	AFE_CS=1
//call			::	none
//effect		::	none
//=========================================================
void	AFE_CS_DISABLE( void )
{
    CS_ATM90E36_Set();
}
//=========================================================
//decription	::	AFE configure zx0
//function		::	AFE_Configure_ZX0
//Input			::	none
//Output		::	none
//call			::	pmc_enable_periph_clk,pio_set_debounce_filter
//					gpio_configure_pin,pio_enable_interrupt
//effect		::	none
//=========================================================
void	AFE_Configure_ZX0( void )
{ 
}
//=========================================================
//decription	::	AFE ZX0 interrupt process
//function		::	AFE_ZX0_INT_handler
//Input			::	none
//Output		::	none
//call			::	none
//effect		::	none
//=========================================================
void	AFE_ZX0_INT_handler( void )
{
//    if( pio_get_interrupt_status( AFE_ZX0_PIO ) )
//    {
//		if ( !pio_get_pin_value( AFE_ZX0_PIN ) )
//		{
//			VAFE.IntNum[ZX0] ++;
//		}
//    }
}
//=========================================================
//decription	::	AFE configure zx1
//function		::	AFE_Configure_ZX1
//Input			::	none
//Output		::	none
//call			::	pmc_enable_periph_clk,pio_set_debounce_filter
//					gpio_configure_pin,pio_enable_interrupt
//effect		::	none
//=========================================================
void	AFE_Configure_ZX1( void )
{
}
//=========================================================
//decription	::	AFE ZX1 interrupt process
//function		::	AFE_ZX1_INT_handler
//Input			::	none
//Output		::	none
//call			::	none
//effect		::	none
//=========================================================
void	AFE_ZX1_INT_handler( void )
{
}
//=========================================================
//decription	::	AFE configure zx2
//function		::	AFE_Configure_ZX2
//Input			::	none
//Output		::	none
//call			::	pmc_enable_periph_clk,pio_set_debounce_filter
//					gpio_configure_pin,pio_enable_interrupt
//effect		::	none
//=========================================================
void	AFE_Configure_ZX2( void )
{    
}

//=========================================================
//decription	::	AFE ZX2 interrupt process
//function		::	AFE_ZX2_INT_handler
//Input			::	none
//Output		::	none
//call			::	none
//effect		::	none
//=========================================================
void	AFE_ZX2_INT_handler( void )
{
}
//=========================================================
//decription	::	AFE configure CF1
//function		::	AFE_Configure_CF1
//Input			::	none
//Output		::	none
//return        ::  1:configure is success,0:failure
//call			::	pmc_enable_periph_clk,pio_set_debounce_filter
//					gpio_configure_pin,pio_enable_interrupt
//effect		::	none
//=========================================================
uint32_t	AFE_Configure_CF1( void )
{
    return(1);
}
//=========================================================
//decription	::	AFE CF1 interrupt process
//function		::	AFE_CF1_INT_handler
//Input			::	none
//Output		::	none
//call			::	none
//effect		::	none
//=========================================================
void	AFE_CF1_INT_handler( void )
{
}
//=========================================================
//decription	::	AFE configure CF2
//function		::	AFE_Configure_CF2
//Input			::	none
//Output		::	none
//return        ::  1:configure is success,0:failure
//call			::	pmc_enable_periph_clk,pio_set_debounce_filter
//					gpio_configure_pin,pio_enable_interrupt
//effect		::	none
//=========================================================
uint32_t    AFE_Configure_CF2( void )
{
    return(1);
}
//=========================================================
//decription	::	AFE CF2 interrupt process
//function		::	AFE_CF2_INT_handler
//Input			::	none
//Output		::	none
//call			::	none
//effect		::	none
//=========================================================
void	AFE_CF2_INT_handler( void )
{   
	
}
//=========================================================
//decription	::	AFE configure CF3
//function		::	AFE_Configure_CF3
//Input			::	none
//Output		::	none
//call			::	pmc_enable_periph_clk,pio_set_debounce_filter
//					gpio_configure_pin,pio_enable_interrupt
//effect		::	none
//=========================================================
void	AFE_Configure_CF3( void )
{   
}
//=========================================================
//decription	::	AFE CF3 interrupt process
//function		::	AFE_CF3_INT_handler
//Input			::	none
//Output		::	none
//call			::	none
//effect		::	none
//=========================================================
void	AFE_CF3_INT_handler( void )
{   
}
//=========================================================
//decription	::	AFE configure CF4
//function		::	AFE_Configure_CF4
//Input			::	none
//Output		::	none
//call			::	pmc_enable_periph_clk,pio_set_debounce_filter
//					gpio_configure_pin,pio_enable_interrupt
//effect		::	none
//=========================================================
void	AFE_Configure_CF4( void )
{   
}
//=========================================================
//decription	::	AFE CF4 interrupt process
//function		::	AFE_CF4_INT_handler
//Input			::	none
//Output		::	none
//call			::	none
//effect		::	none
//=========================================================
void	AFE_CF4_INT_handler( void )
{   
}
//=========================================================
//decription	::	AFE configure IRQ0
//function		::	AFE_Configure_IRQ0
//Input			::	none
//Output		::	none
//call			::	pmc_enable_periph_clk,pio_set_debounce_filter
//					gpio_configure_pin,pio_enable_interrupt
//effect		::	none
//=========================================================
void	AFE_Configure_IRQ0(void)
{	
    
}
//=========================================================
//decription	::	AFE IRQ0 interrupt process
//function		::	AFE_IRQ0_INT_handler
//Input			::	none
//Output		::	none
//call			::	none
//effect		::	none
//=========================================================
void	AFE_IRQ0_INT_handler(void)
{
    
}
//=========================================================
//decription	::	AFE configure IRQ1
//function		::	AFE_Configure_IRQ1
//Input			::	none
//Output		::	none
//call			::	pmc_enable_periph_clk,pio_set_debounce_filter
//					gpio_configure_pin,pio_enable_interrupt
//effect		::	none
//=========================================================
void	AFE_Configure_IRQ1(void)
{
	
}
//=========================================================
//decription	::	AFE IRQ1 interrupt process
//function		::	AFE_IRQ1_INT_handler
//Input			::	none
//Output		::	none
//call			::	none
//effect		::	none
//=========================================================
void	AFE_IRQ1_INT_handler(void)
{
    
}

//============================================================
//decription	::	AFE configure WarmOut
//function		::	AFE_Configure_WarmOut
//Input			::	none
//Output		::	none
//call			::	pmc_enable_periph_clk,
//					gpio_configure_pin,pio_set_debounce_filter
//effect		::	none
//=========================================================
void	AFE_Configure_WarmOut( void )
{
}
void	AFE_Warnout_INT_handler(void)
{
    
}


void spi_trx_done_handler(uintptr_t context)
{   
    SPI_trx_done=1;
}

void spi_clear_trx(void)
{
    SPI_trx_done=0;

}

uint8_t spi_check_trx(void)
{
    return (SPI_trx_done);
}


void spi_reg_callback(void)
{
    SERCOM4_SPI_CallbackRegister(spi_trx_done_handler,0);
}



void    ADE_90e36_Rmmode(void)
{
    uint32_t val;
    val = Read_AFE_1Reg(P3_MMode0);

    #ifdef DEBUG_AFE

    printf("\nMMODE0: 0x%x%x",(uint8_t)val>>8,(uint8_t)val);

    #endif


}

//=========================================================
//decription	::	configure AFE interrupt
//function		::	Configure_AFE_Int
//Input			::	none
//Output		::	none
//call			::	none
//effect		::	none
//=========================================================
void	Configure_AFE_Int( void )
{
            AFE_Configure_ZX0();
            AFE_Configure_ZX1();
            AFE_Configure_ZX2();

            AFE_Configure_CF1();
            AFE_Configure_CF2();
            AFE_Configure_CF3();
            AFE_Configure_CF3();
            ADE_90e36_Rmmode();
            
            VAFE_MODIFY.conf.frequency = 5000;
            VAFE_MODIFY.conf.i_scale =0;
            VAFE_MODIFY.conf.mc =3200;
            VAFE_MODIFY.conf.mt =0;
            VAFE_MODIFY.conf.pga =0;
            VAFE_MODIFY.conf.pstart =0;
            VAFE_MODIFY.conf.qstart =0;
            VAFE_MODIFY.conf.sstart =0;
            VAFE_MODIFY.conf.u_scale = 0;       
            Configure_AFE(VAFE_MODIFY.conf);
 }
//=========================================================
//decription	::	AFE SPI bus Inition
//function		::	AFE_SPI_Init
//Input			::	none
//Output		::	none
//call			::	none
//effect		::	none
//=========================================================
void	AFE_SPI_Init( void )
{
            AFE_DMA_DISABLE();
            SET_AFE_MODE( Nomal_Mode );
            Configure_AFE_Int();
#ifdef DEBUG_AFE
        printf("AFE Configuration Done\n");
#endif
            //AFE_Configure_IRQ1();
            //AFE_Configure_WarmOut();
            //AFE_Configure_IRQ0();

}

int Identify_atm90e36a(void)
{
    uint32_t	val;
    uint16_t	adr;

   
            VAFE.id = AT90E36A;
            adr = AT90E3x_ChipID_Adr;	//
            SYSTICK_DelayMs(20);
            val = Read_AFE_1Reg( adr );
#ifdef DEBUG_AFE
        printf("CHIP ID = %x%x, ADDR=%d\n",(uint8_t)(val>>8),(uint8_t)val,adr);
#endif
                if ( val == AT90E36A_CHIPID )
                {
#ifdef DEBUG_AFE
                    printf("ATM90E36A Found\n");
#endif
                    AFE_SPI_Init();    
                   return 1;
                }

                return 0;



}

//=========================================================
//decription	::	identify afe type
//function		::	Identify_AFE_Type
//Input			::	none
//Output		::	none
//call			::	afe_xx.app()
//effect		::	vafe.id
//=========================================================
void	Identify_AFE_Type( void )
{
//    uint32_t	i;
    uint32_t	val;
    uint16_t	adr;

   
            VAFE.id = AT90E36A;
            adr = AT90E3x_ChipID_Adr;	//
       
        SYSTICK_DelayMs(20);//Delay_N_ms( 20 );
        val = Read_AFE_1Reg( adr );
        
#ifdef DEBUG_AFE
        printf("CHIP ID = %x%x, ADDR=%d\n",(uint8_t)(val>>8),(uint8_t)val,adr);
#endif
        __NOP();
        __NOP();
        switch ( val )
        {
            case	AT90E25_CHIPID:
            {
                val = Read_AFE_1Reg( 0x16 );
                if ( val == 0x8097 )
                {
                    VAFE.id = AT90E25;
                    //i = 15;
                }
                if ( val == 0x8077 )
                {
                    VAFE.id = AT90E24;
                   // i = 15;
                }
            }
            break;
            case	AT90E23_CHIPID:
            {
                VAFE.id = AT90E23;
                //i = 15;
            }
            break;
            case	AT90E36_CHIPID:
            {
                val = Read_AFE_1Reg( adr );
                if ( val == AT90E36_CHIPID )
                {
                    VAFE.id = AT90E36;
                    AFE_SPI_Init();
                   // i = 15;
                }
            }
            break;
            case	AT90E36A_CHIPID:
            {
                val = Read_AFE_1Reg( adr );
                if ( val == AT90E36A_CHIPID )
                {
#ifdef DEBUG_AFE
                    printf("ATM90E36A Found\n");
#endif
                    VAFE.id = AT90E36A;
                    AFE_SPI_Init();    
                   // i = 15;
                }
            }
            break;
            case	AT90E32_CHIPID:
            {
                val = Read_AFE_1Reg( 0x30 );
                if ( val == 0x6886 )
                {
                    VAFE.id = AT90E32;
                }
                else
                {
                    VAFE.id = AT90E32AS; //AT90E32AS_VB_CHIPID;
                }
               /// i = 15;
            }
            break;
            case	AT90E32A_CHIPID:
            {
                val = Read_AFE_1Reg( adr );
                if ( val == AT90E32A_CHIPID )
                {
                    VAFE.id = AT90E32A;
                 //   i = 15;
                }
            }
            break;
            case	AT90E32AS_VA_CHIPID:
            {
                val = Read_AFE_1Reg( adr );
                if ( val == AT90E32AS_VA_CHIPID )
                {
                    VAFE.id = AT90E32AS;
                  //  i = 15;
                }
            }
            break;
            default: {
                
#ifdef DEBUG_AFE
                printf("Wrong CHIP ID detected\n");
#endif                

            }

        }
    

    VAFE.sagstatus.HWORD = 0;
    VAFE.measure_en_timer = 0;
}
//=========================================================
//decription	::	read single register data from AFE via spi bus
//function		::	Read_AFE_1Reg
//Input			::	regaddr
//Output		::	read out data
//call			::	Delay_N_us()
//effect		::	sck=0
//=========================================================
uint32_t Read_AFE_1Reg( uint16_t regaddr )
{
    uint16_t	adr;
    uint32_t	rd_data = 0;
    uint8_t return_sta;
    
    uint8_t txBuffer[4];
    uint8_t rxBuffer[4];
          
    
    switch ( VAFE.id )
    {
        case	AT90E25:
        case	AT90E24:
        case	AT90E23:
        {
#ifdef DEBUG_AFE
            printf("SINGLE PHASE AFE NOT SUPPORTED\n");
#endif
            return 0;
        }
        break;
        case	AT90E32:
        case	AT90E32A:
        case	AT90E32AS:
        case	AT90E36:
        case	AT90E36A:
        {
            adr = ( uint16_t )( regaddr & 0x7FFF );
        }
        break;
        default :
        {
#ifdef DEBUG_AFE
            printf("WRONG AFE\n");
#endif
            
            return 0;
        }
        break;
    }
    txBuffer[0] = 0x80 |(adr>>8);
    txBuffer[1] = 0xFF & (adr);
    AFE_CS_ENABLE();
    spi_clear_trx();
    return_sta = SERCOM4_SPI_Write(&txBuffer[0], 2);
//    SYSTICK_DelayUs(16);
    if(return_sta == false)
         {
            #ifdef DEBUG_AFE
            printf("==AFE SPI WRITE ISSUE===\n");
            #endif
             return 0;
         }
    while(spi_check_trx()==0);
    
    spi_clear_trx();
    return_sta  = SERCOM4_SPI_Read(&rxBuffer[0],2);
    
    if(return_sta == false)
    {
            #ifdef DEBUG_AFE
             printf("===AFE SPI READ ISSUE==");
            #endif
             return 0;
    }
    while(spi_check_trx()==0);
   // SYSTICK_DelayUs(16);
   AFE_CS_DISABLE();
   
   rd_data = rxBuffer[0];
   rd_data = rd_data<<8;
   rd_data = rd_data | rxBuffer[1];
   
   return (rd_data);
    
}
//=========================================================
//decription	::	write single register data from AFE via spi bus
//function		::	write_AFE_1Reg
//Input			::	regaddr,regdata
//Output		::	1=success,0=failure
//call			::	Delay_N_us()
//effect		::	sck=0
//=========================================================
uint32_t write_AFE_1Reg( uint16_t regaddr, uint16_t regdata )
{
   
    
    uint8_t txBuffer[4];
      uint8_t returnval;  
      
    

    switch ( VAFE.id )
    {
        case	AT90E25:
        case	AT90E24:
        case	AT90E23:
        {
#ifdef DEBUG_AFE
            
            printf("1PHASE AFE NOT Supported\n");
            return 0;
#endif
        }
        break;
        case	AT90E32:
        case	AT90E32A:
        case	AT90E32AS:
        case	AT90E36:
        case	AT90E36A:
        {
           
        }
        break;
        default :
        {
 #ifdef DEBUG_AFE
            
            printf("NO VALID AFE PRESENT\n");
            return 0;
#endif
        }
        break;
    }
    regaddr = regaddr & 0x7FFF;
    txBuffer[0] = regaddr>>8;
      txBuffer[1] = 0xFF & regaddr;
      txBuffer[2] = regdata>>8;
      txBuffer[3] = 0xFF & regdata;
      
    AFE_CS_ENABLE();
    
    spi_clear_trx();
    returnval = SERCOM4_SPI_Write(&txBuffer, 4);
    if(returnval == false)
    {
            #ifdef DEBUG_AFE
             printf("===AFE SPI WRITE ISSUE==");
            #endif
             return 0;
    }
    while(spi_check_trx()==0);
    
    //SYSTICK_DelayUs(32);
    AFE_CS_DISABLE();
    return(returnval);

}
//=========================================================
//decription	::	communicate read AFE single register
//function		::	CMD_Rd_AFE_Reg
//Input			::	ptr,regaddr
//Output		::	ptr->read out data
//call			::
//effect		::	sck=0
//=========================================================
uint32_t	CMD_Rd_AFE_Reg( uint8_t *ptr, uint16_t regadr )
{
    uint32_t	val;
    val = Read_AFE_1Reg( regadr );
    __NOP();
    *ptr = ( uint8_t )( val );
    *( ptr + 1 ) = ( uint8_t )( val >> 8 );
    return ( 0x2E );
}
//=========================================================
//decription	::	communicate write AFE single register
//function		::	CMD_Wr_AFE_Reg
//Input			::	ptr regadr
//Output		::	0x2F->success,0x02->failure
//call			::	write_AFE_1Reg
//effect		::
//=========================================================
uint32_t	CMD_Wr_AFE_Reg( uint8_t *ptr, uint16_t regadr )
{
    uint16_t	val;
    val = ( uint16_t )( *( ptr + 1 ) );
    val = val << 8;
    val |= ( uint16_t )( *( ptr + 0 ) );
    if ( write_AFE_1Reg( regadr, val ) )
    {
        return ( 0x2F );
    }
    else
    {
        return ( 0x02 );
    }
}
//=========================================================
//decription	::	sag check
//function		::	Sag_check
//Input			::	none
//Output		::	none
//call			::	VAFE.sagstatus
//effect		::
//=========================================================
void	Sag_check( void )
{
    uint32_t	val;
    VAFE.sagstatus.HWORD &= 0xFF00;
    if ( ( VAFE.id == AT90E25 ) || ( VAFE.id == AT90E24 ) || ( VAFE.id == AT90E23 ) )
    {
        val = Read_AFE_1Reg( SysStatus );
        if ( val & 0x02 )
        {
            VAFE.sagstatus.BIT.UaSag = 1;
        }
    }
    else
    {
        if ( VAFE.id == AT90E32AS )
        {
            val = Read_AFE_1Reg( P3_2AS_EMMState1 );
            val = val >> 8;
        }
        else
        {
            val = Read_AFE_1Reg( P3_EnStatus1 );
        }
        if ( val & 0x10 )
        {
            VAFE.sagstatus.BIT.UcSag = 1;
        }
        if ( val & 0x20 )
        {
            VAFE.sagstatus.BIT.UbSag = 1;
        }
        if ( val & 0x40 )
        {
            VAFE.sagstatus.BIT.UaSag = 1;
        }
    }
}
//=========================================================
//decription	::	enable harmonic calculate
//function		::	Enable_Harmonic_Calculate
//Input			::	none
//Output		::	none
//call			::	write_AFE_1Reg
//effect		::	thd_timer,thd_status
//=========================================================
void	Enable_Harmonic_Calculate( void )
{
    uint32_t	val;
    val = write_AFE_1Reg( 0x1D1, 0x01 );	//enable dft calculate
    if ( val )
    {
        VAFE.thd_timer = 101;	//505ms=101*5ms
    }
    else
    {
        VAFE.thd_timer = 0;
    }
    VAFE.thd_status = IsFailed;
}

//=========================================================
//decription	::	read measure parameter
//function		::	Rd_Measure_Parameter
//Input			::	regh_addr regl_addr
//Output		::	(regh_addr)<<16 + (regl_addr)
//call			::	Read_AFE_1Reg
//effect		::
//=========================================================
uint32_t	Rd_Measure_Parameter( uint16_t regh_addr, uint16_t regl_addr )
{
    uint32_t	val, val_h, val_l;
    val_h = Read_AFE_1Reg( regh_addr );
    val_l = Read_AFE_1Reg( regl_addr );
    val = Read_AFE_1Reg( regh_addr );
    if ( val_h != val )
    {
        val_h = Read_AFE_1Reg( regh_addr );
        val_l = Read_AFE_1Reg( regl_addr );
    }
    val = val_h << 16;
    val |= val_l;
		
    return ( val );
}
//=========================================================
//decription	::	calculate voltage or current mull scale
//function		::	Calculate_V_I_Mul_Scal
//Input			::	rmsval,scale
//Output		::	rmsval*f(scale)
//return		::	result
//call			::	none
//effect		::
//=========================================================
uint32_t	Calculate_V_I_Mul_Scal( uint32_t rmsval, uint16_t scale )
{
    uint32_t	m;
    m = rmsval;
    /*
    switch ( scale )
    {
        case	0:
        {
            m = m >> 4;
        }
        break;
        case	1:
        {
            m = m >> 3;
        }
        break;
        case	2:
        {
            m = m >> 2;
        }
        break;
        case	3:
        {
            m = m >> 1;
        }
        break;
        case	5:
        {
            m = m << 1;
        }
        break;
        case	6:
        {
            m = m << 2;
        }
        break;
        case	7:
        {
            m = m << 3;
        }
        break;
        case	8:
        {
            m = m << 4;
        }
        break;
    }
        */
    return ( m );
}
//=========================================================
//decription	::	calculate voltage or current rms
//function		::	Calculate_V_I_RMS
//Input			::	rmsptr rmsval
//Output		::	rmsval->ptr (0xxx.xxxx) V
//								(xxx.xxxxx) A
//return		::	1:success,3:failed
//call			::	none
//effect		::
//=========================================================
uint32_t	Calculate_V_I_RMS( uint32_t *rmsptr, uint32_t rmsval )
{
    uint32_t	m;

    
    m = rmsval >> 8;
    *rmsptr = ( m % 1000000 ) / 100000;
    *rmsptr = *rmsptr << 4;
    *rmsptr |= ( m % 100000 ) / 10000;
    *rmsptr = *rmsptr << 4;
    *rmsptr |= ( m % 10000 ) / 1000;
    *rmsptr = *rmsptr << 4;
    *rmsptr |= ( m % 1000 ) / 100;
    *rmsptr = *rmsptr << 4;
    *rmsptr |= ( m % 100 ) / 10;
    *rmsptr = *rmsptr << 4;
    *rmsptr |= ( m % 10 );

    m = ( rmsval % 256 ) * 100;
    *rmsptr = *rmsptr << 4;
    *rmsptr |= ( m >> 8 ) / 10;
    *rmsptr = *rmsptr << 4;
    *rmsptr |= ( ( m >> 8 ) % 10 );
    




    return ( 1 );
}
//=========================================================
//decription	::	calculate power
//function		::	Calculate_Power
//Input			::	rmsptr rmsval
//Output		::	rmsval->ptr   (xxxxx.xxx w)
//call			::	none
//effect		::
//=========================================================
void	Calculate_Power( uint32_t *rmsptr, uint32_t rmsval )
{
    uint64_t	m;
    if ( VAFE.id == AT90E32AS )
    {
        m = rmsval;
        m = m * 1000;       // xxxxx.xxx w
        m = m / 3125;		//*0.00032w
        *rmsptr = ( uint8_t )( ( m % 100000000 ) / 10000000 );
        *rmsptr = *rmsptr << 4;
        *rmsptr |= ( uint8_t )( ( m % 10000000 ) / 1000000 );
        *rmsptr = *rmsptr << 4;
        *rmsptr |= ( uint8_t )( ( m % 1000000 ) / 100000 );
        *rmsptr = *rmsptr << 4;
        *rmsptr |= ( uint8_t )( ( m % 100000 ) / 10000 );
        *rmsptr = *rmsptr << 4;
        *rmsptr |= ( uint8_t )( ( m % 10000 ) / 1000 );
        *rmsptr = *rmsptr << 4;
        *rmsptr |= ( uint8_t )( ( m % 1000 ) / 100 );
        *rmsptr = *rmsptr << 4;
        *rmsptr |= ( uint8_t )( ( m % 100 ) / 10 );
        *rmsptr = *rmsptr << 4;
        *rmsptr |= ( uint8_t )( ( m % 10 ) );
    }
    else
    {
        m = rmsval >> 8;		//it is interger
        *rmsptr = ( m % 100000 ) / 10000;
        *rmsptr = *rmsptr << 4;
        *rmsptr |= ( m % 10000 ) / 1000;
        *rmsptr = *rmsptr << 4;
        *rmsptr |= ( m % 1000 ) / 100;
        *rmsptr = *rmsptr << 4;
        *rmsptr |= ( m % 100 ) / 10;
        *rmsptr = *rmsptr << 4;
        *rmsptr |= ( m % 10 );

        m = ( ( rmsval % 256 ) * 1000 );	//it is decimal
        *rmsptr = *rmsptr << 4;
        *rmsptr |= ( m >> 8 ) / 100;
        *rmsptr = *rmsptr << 4;
        *rmsptr |= ( ( m >> 8 ) % 100 ) / 10;
        *rmsptr = *rmsptr << 4;
        *rmsptr |= ( ( m >> 8 ) % 10 );
    }
}
//=========================================================
//decription	::	calculate power factor
//function		::	Calculate_PowerFactor
//Input			::	rmsptr rmsval
//Output		::	rmptr->   (x.xxx )
//call			::	none
//effect		::
//=========================================================
void	Calculate_PowerFactor( uint32_t *rmsptr, uint32_t rmsval )
{
    uint32_t	m;

    m = ( rmsval & 0x7FFF );
    *rmsptr = ( m % 10000 ) / 1000;
    *rmsptr = *rmsptr << 4;
    *rmsptr |= ( m % 1000 ) / 100;
    *rmsptr = *rmsptr << 4;
    *rmsptr |= ( m % 100 ) / 10;
    *rmsptr = *rmsptr << 4;
    *rmsptr |= ( m % 10 );
}
//=========================================================
//decription	::	calculate frequence
//function		::	Calculate_Frequency
//Input			::	rmsptr rmsval
//Output		::	rmsptr-> (xx.xx )
//return		::	1:success,3:failed
//call			::	none
//effect		::
//=========================================================
uint32_t	Calculate_Frequency( uint32_t *rmsptr, uint32_t rmsval )
{
    uint32_t	m;
    m = rmsval;

    *rmsptr = ( m % 10000 ) / 1000;
    *rmsptr = *rmsptr << 4;
    *rmsptr |= ( m % 1000 ) / 100;
    *rmsptr = *rmsptr << 4;
    *rmsptr |= ( m % 100 ) / 10;
    *rmsptr = *rmsptr << 4;
    *rmsptr |= ( m % 10 );

    return ( 1 );
}
//=========================================================
//decription	::	calculate thdnx
//function		::	Calculate_THDNx
//Input			::	rmsptr rmsval
//Output		::	rmsptr-> (xxxx.xxxx )
//return		::	1:success,3:failed
//call			::	none
//effect		::
//=========================================================
uint32_t	Calculate_THDNx( uint32_t *rmsptr, uint32_t rmsval )
{
    uint32_t	m;
    m = rmsval * 100;

    *rmsptr = ( m % 100000000 ) / 10000000;
    *rmsptr = *rmsptr << 4;
    *rmsptr |= ( m % 10000000 ) / 1000000;
    *rmsptr = *rmsptr << 4;
    *rmsptr |= ( m % 1000000 ) / 100000;
    *rmsptr = *rmsptr << 4;
    *rmsptr |= ( m % 100000 ) / 10000;
    *rmsptr = *rmsptr << 4;
    *rmsptr |= ( m % 10000 ) / 1000;
    *rmsptr = *rmsptr << 4;
    *rmsptr |= ( m % 1000 ) / 100;
    *rmsptr = *rmsptr << 4;
    *rmsptr |= ( m % 100 ) / 10;
    *rmsptr = *rmsptr << 4;
    *rmsptr |= ( m % 10 );

    return ( 1 );
}
//=========================================================
//decription	::	calculate angle
//function		::	Calculate_angle
//Input			::	rmsptr rmsval
//Output		::	rmsptr-> (xxx.x )
//call			::	none
//effect		::
//=========================================================
void	Calculate_angle( uint32_t *rmsptr, uint32_t rmsval )
{
    uint32_t	m;

    m = rmsval & 0x7FFF;

    *rmsptr = ( m % 10000 ) / 1000;
    *rmsptr = *rmsptr << 4;
    *rmsptr |= ( m % 1000 ) / 100;
    *rmsptr = *rmsptr << 4;
    *rmsptr |= ( m % 100 ) / 10;
    *rmsptr = *rmsptr << 4;
    *rmsptr |= ( m % 10 );
}
//=========================================================
//decription	::	calculate voltage or current peak
//function		::	Calculate_V_I_Peak
//Input			::	rmsptr rmsval regid
//Output		::	rmsptr->  (xxxx ) V/A
//return		::	1:success,3:failed
//call			::	Read_AFE_1Reg
//effect		::
//result :: V_peak=rmsval*UxGain/100*2^13
//			I_peak=rmsval*IxGain/1000*2^13
//=========================================================
uint32_t	Calculate_V_I_Peak( uint32_t *rmsptr, uint32_t rmsval, uint32_t regid )
{
    uint32_t	val;
    uint16_t	reg_addr, ratio = 0;
    switch ( regid )
    {
        case	Ua:
        {
            reg_addr = P3_UGainA;
            ratio = 100;
        }
        break;
        case	Ub:
        {
            reg_addr = P3_UGainB;
            ratio = 100;
        }
        break;
        case	Uc:
        {
            reg_addr = P3_UGainC;
            ratio = 100;
        }
        break;
        case	Ia:
        {
            reg_addr = P3_IGainA;
            ratio = 1000;
        }
        break;
        case	Ib:
        {
            reg_addr = P3_IGainB;
            ratio = 1000;
        }
        break;
        case	Ic:
        {
            reg_addr = P3_IGainC;
            ratio = 1000;
        }
        break;

    }
    if ( ratio == 100 || ratio == 1000 )
    {
        val = Read_AFE_1Reg( reg_addr );
        val = val * rmsval;
        val = val >> 13;
        val = val / ratio;

        *rmsptr = ( val % 100000 ) / 10000;
        *rmsptr = *rmsptr << 4;
        *rmsptr |= ( val % 1000 ) / 100;
        *rmsptr = *rmsptr << 4;
        *rmsptr |= ( val % 100 ) / 10;
        *rmsptr = *rmsptr << 4;
        *rmsptr |= ( val % 10 );

        return ( 1 );
    }
    else
    {
        *rmsptr = 0;
        return ( 3 );
    }
}
//=========================================================
//decription	::	calculate current or voltage harmonic ratio
//function		::	Calculate_I_V_HarmonicRatio
//Input			::	reg_addr
//Output		::	current or voltage harmonic ratio
//call			::	Read_AFE_1Reg
//effect		::
//=========================================================
uint32_t	Calculate_I_V_HarmonicRatio( uint16_t reg_addr )
{
    uint32_t	val;
    val = Read_AFE_1Reg( reg_addr );
    val = val * 100;
    val = val >> 14;
    return ( val );
}
//=========================================================
//decription	::	calculate current or voltage fundaamental
//function		::	Calculate_I_V_Fundamental
//Input			::	reg_addr,scale
//Output		::	current or voltage harmonic ratio
//call			::	Read_AFE_1Reg
//effect		::
//=========================================================
float	Calculate_I_V_Fundamental( uint16_t reg_addr, uint16_t scale )
{
    float	val;
    val = 3.2656;
    val = val * Read_AFE_1Reg( reg_addr );
    val = val / scale;
    return ( val );
}
//=========================================================
//decription	::	measure rms
//function		::	Measure_RMS
//Input			::	ptr,rms_id
//Output		::	measure result save into ptr point dada
//return		::	1:success,2:data is negative,3:failed
//call			::	Read_AFE_1Reg,Rd_Measure_Parameter,...
//effect		::
//format (BCD)	::	I_rms (xxx.xxxxx)A     		U_rms (xxxx.xxxx)V
//				::	Power (xxxxx.xxx)W/Var/VA   Freq (0000xx.xx)Hz
//				::	Angle (0000xxx.x)º	   		Factor (0000x.xxx)
//				::	THDNx (xxxx.xxxx)%
//=========================================================
uint32_t	Measure_RMS( uint32_t *ptr, const RMS_TYPE rms_id )
{
    uint32_t	val;
    uint32_t	error_type;
    //	uint32_t	*ptr;
    error_type = 3;	//measure is failed
    if ( VAFE.measure_en_timer != 0 )
    {
        VAFE.measure_en_timer--;
        return ( error_type );
    }
    switch ( rms_id )
    {
        case	Ua:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val = Rd_Measure_Parameter( ( uint16_t )P3_UrmsA, ( uint16_t )P3_UrmsALSB );
                val = val >> 8;
                //val =val*VAFE.uiscal.BIT.U_SCALE;
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.U_SCALE );
                //ptr =&VAFE.RMS[Ua];
                error_type = Calculate_V_I_RMS( ptr, val );
            }
            if ( ( VAFE.id == AT90E25 ) || ( VAFE.id == AT90E24 ) || ( VAFE.id == AT90E23 ) )
            {
                val = Read_AFE_1Reg( Urms );
                //val =val*VAFE.uiscal.BIT.U_SCALE;
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.U_SCALE );
                val = val << 8;		//*256
                //ptr =&VAFE.RMS[Ua];
                error_type = Calculate_V_I_RMS( ptr, val );
            }
        }
        break;
        case	Ub:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val = Rd_Measure_Parameter( ( uint16_t )P3_UrmsB, ( uint16_t )P3_UrmsBLSB );
                val = val >> 8;
                //val =val*VAFE.uiscal.BIT.U_SCALE;
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.U_SCALE );
                //ptr =&VAFE.RMS[Ub];
                error_type = Calculate_V_I_RMS( ptr, val );
            }
        }
        break;
        case	Uc:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val = Rd_Measure_Parameter( ( uint16_t )P3_UrmsC, ( uint16_t )P3_UrmsCLSB );
                val = val >> 8;
                //val =val*VAFE.uiscal.BIT.U_SCALE;
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.U_SCALE );
                //ptr =&VAFE.RMS[Uc];
                error_type = Calculate_V_I_RMS( ptr, val );
            }
        }
        break;
        case	Ia:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val = Rd_Measure_Parameter( ( uint16_t )P3_IrmsA, ( uint16_t )P3_IrmsALSB );
                val = val >> 8;
                //val =val*VAFE.uiscal.BIT.I_SCALE;
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.I_SCALE );
                //ptr =&VAFE.RMS[Ia];
                error_type = Calculate_V_I_RMS( ptr, val );
            }
            if ( ( VAFE.id == AT90E25 ) || ( VAFE.id == AT90E24 ) || ( VAFE.id == AT90E23 ) )
            {
                val = Read_AFE_1Reg( Irms );
                //val =val*VAFE.uiscal.BIT.I_SCALE;
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.I_SCALE );
                val = val << 8;		//*256
                //ptr =&VAFE.RMS[Ia];
                error_type = Calculate_V_I_RMS( ptr, val );
            }
        }
        break;
        case	Ib:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val = Rd_Measure_Parameter( ( uint16_t )P3_IrmsB, ( uint16_t )P3_IrmsBLSB );
                val = val >> 8;
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.I_SCALE );
                //ptr =&VAFE.RMS[Ib];
                error_type = Calculate_V_I_RMS( ptr, val );
            }
        }
        break;
        case	Ic:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val = Rd_Measure_Parameter( ( uint16_t )P3_IrmsC, ( uint16_t )P3_IrmsCLSB );
                val = val >> 8;
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.I_SCALE );
                //ptr =&VAFE.RMS[Ic];
                error_type = Calculate_V_I_RMS( ptr, val );
            }
        }
        break;
        case	In:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val	= Read_AFE_1Reg( ( uint16_t )P3_IrmsN0 );
                //val =val*VAFE.uiscal.BIT.I_SCALE;
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.I_SCALE );
                val = val << 8;		//*256
                //ptr =&VAFE.RMS[In];
                error_type = Calculate_V_I_RMS( ptr, val );
            }
            if ( ( VAFE.id == AT90E25 ) || ( VAFE.id == AT90E24 ) || ( VAFE.id == AT90E23 ) )
            {
                val = Read_AFE_1Reg( Irms2 );
                //val =val*VAFE.uiscal.BIT.I_SCALE;
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.I_SCALE );
                val = val << 8;	//*256
                //ptr =&VAFE.RMS[In];
                error_type = Calculate_V_I_RMS( ptr, val );
            }
        }
        break;
        case	Pt:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val = Rd_Measure_Parameter( ( uint16_t )P3_PmeanT, ( uint16_t )P3_PmeanTLSB );
                if ( ( val & 0x80000000 ) == 0x80000000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                    VAFE.sagstatus.BIT.PTDir = 1;
                }
                else
                {
                    error_type = 1;
                    VAFE.sagstatus.BIT.PTDir = 0;
                }
                if ( VAFE.id != AT90E32AS )
                {
                    val = val >> 6;		//*4
                }
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.I_SCALE );
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.U_SCALE );
                //ptr =&VAFE.RMS[Pt];
                Calculate_Power( ptr, val );
            }
        }
        break;
        case	Pa:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val = Rd_Measure_Parameter( ( uint16_t )P3_PmeanA, ( uint16_t )P3_PmeanALSB );
                if ( ( val & 0x80000000 ) == 0x80000000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                if ( VAFE.id != AT90E32AS )
                {
                    val = val >> 8;		//
                }
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.I_SCALE );
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.U_SCALE );
                //ptr =&VAFE.RMS[Pa];
                Calculate_Power( ptr, val );
            }
            if ( ( VAFE.id == AT90E25 ) || ( VAFE.id == AT90E24 ) || ( VAFE.id == AT90E23 ) )
            {
                val = Read_AFE_1Reg( Pmean );
                if ( ( val & 0x8000 ) == 0x8000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                    VAFE.sagstatus.BIT.PTDir = 1;
                }
                else
                {
                    error_type = 1;
                    VAFE.sagstatus.BIT.PTDir = 0;
                }
                val = ( val & 0x7FFF );
                val = val << 8;	//*256
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.I_SCALE );
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.U_SCALE );
                //ptr =&VAFE.RMS[In];
                Calculate_Power( ptr, val );
            }
        }
        break;
        case	Pb:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val = Rd_Measure_Parameter( ( uint16_t )P3_PmeanB, ( uint16_t )P3_PmeanBLSB );
                if ( ( val & 0x80000000 ) == 0x80000000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                if ( VAFE.id != AT90E32AS )
                {
                    val = val >> 8;		//
                }
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.I_SCALE );
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.U_SCALE );
                //ptr =&VAFE.RMS[Pb];
                Calculate_Power( ptr, val );
            }
        }
        break;
        case	Pn:
        {
            if ( ( VAFE.id == AT90E25 ) || ( VAFE.id == AT90E24 ) || ( VAFE.id == AT90E23 ) )
            {
                val = Read_AFE_1Reg( Pmean2 );
                if ( ( val & 0x8000 ) == 0x8000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                val = ( val & 0x7FFF );
                val = val << 8;	//*256
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.I_SCALE );
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.U_SCALE );
                //ptr =&VAFE.RMS[Pn];
                Calculate_Power( ptr, val );
            }
        }
        break;
        case	Pc:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val = Rd_Measure_Parameter( ( uint16_t )P3_PmeanC, ( uint16_t )P3_PmeanCLSB );
                if ( ( val & 0x80000000 ) == 0x80000000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                if ( VAFE.id != AT90E32AS )
                {
                    val = val >> 8;		//
                }
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.I_SCALE );
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.U_SCALE );
                //ptr =&VAFE.RMS[Pc];
                Calculate_Power( ptr, val );
            }
        }
        break;
        case	Qt:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val = Rd_Measure_Parameter( ( uint16_t )P3_QmeanT, ( uint16_t )P3_QmeanTLSB );
                if ( ( val & 0x80000000 ) == 0x80000000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                    VAFE.sagstatus.BIT.QTDir = 1;
                }
                else
                {
                    error_type = 1;
                    VAFE.sagstatus.BIT.QTDir = 0;
                }
                if ( VAFE.id != AT90E32AS )
                {
                    val = val >> 6;		//*4
                }
                //else
                //{
                //	val =val<<2;		//*4
                //}
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.I_SCALE );
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.U_SCALE );
                //ptr =&VAFE.RMS[Qt];
                Calculate_Power( ptr, val );
            }
        }
        break;
        case	Qa:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val = Rd_Measure_Parameter( ( uint16_t )P3_QmeanA, ( uint16_t )P3_QmeanALSB );
                if ( ( val & 0x80000000 ) == 0x80000000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                if ( VAFE.id != AT90E32AS )
                {
                    val = val >> 8;		//
                }
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.I_SCALE );
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.U_SCALE );
                //ptr =&VAFE.RMS[Qa];
                Calculate_Power( ptr, val );
            }
            if ( ( VAFE.id == AT90E25 ) || ( VAFE.id == AT90E24 ) || ( VAFE.id == AT90E23 ) )
            {
                val = Read_AFE_1Reg( Qmean );
                if ( ( val & 0x8000 ) == 0x8000 )
                {
                    val = ~val;
                    error_type = 2;
                    VAFE.sagstatus.BIT.QTDir = 1;
                }
                else
                {
                    error_type = 1;
                    VAFE.sagstatus.BIT.QTDir = 0;
                }
                val &= 0x7FFF;
                val = val << 8;	//*256
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.I_SCALE );
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.U_SCALE );
                //ptr =&VAFE.RMS[Qa];
                Calculate_Power( ptr, val );
            }
        }
        break;
        case	Qb:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val = Rd_Measure_Parameter( ( uint16_t )P3_QmeanB, ( uint16_t )P3_QmeanBLSB );
                if ( ( val & 0x80000000 ) == 0x80000000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                if ( VAFE.id != AT90E32AS )
                {
                    val = val >> 8;		//
                }
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.I_SCALE );
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.U_SCALE );
                //ptr =&VAFE.RMS[Qb];
                Calculate_Power( ptr, val );
            }
        }
        break;
        case	Qn:
        {
            if ( ( VAFE.id == AT90E25 ) || ( VAFE.id == AT90E24 ) || ( VAFE.id == AT90E23 ) )
            {
                val = Read_AFE_1Reg( Qmean2 );
                if ( ( val & 0x8000 ) == 0x8000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                val &= 0x7FFF;
                val = val << 8;	//*256
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.I_SCALE );
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.U_SCALE );
                //ptr =&VAFE.RMS[Qn];
                Calculate_Power( ptr, val );
            }
        }
        break;
        case	Qc:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val = Rd_Measure_Parameter( ( uint16_t )P3_QmeanC, ( uint16_t )P3_QmeanCLSB );
                if ( ( val & 0x80000000 ) == 0x80000000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                if ( VAFE.id != AT90E32AS )
                {
                    val = val >> 8;		//
                }
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.I_SCALE );
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.U_SCALE );
                //ptr =&VAFE.RMS[Qc];
                Calculate_Power( ptr, val );
            }
        }
        break;
        case	SAt:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val = Rd_Measure_Parameter( ( uint16_t )P3_SAmeanT, ( uint16_t )P3_SAmeanTLSB );
                if ( ( val & 0x80000000 ) == 0x80000000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                if ( VAFE.id != AT90E32AS )
                {
                    val = val >> 6;		//*4
                }
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.I_SCALE );
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.U_SCALE );
                //ptr =&VAFE.RMS[SAt];
                Calculate_Power( ptr, val );
            }
        }
        break;
        case	SVt:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A )
            {
                val = Rd_Measure_Parameter( ( uint16_t )P3_SVmeanT, ( uint16_t )P3_SVmeanTLSB );
                if ( ( val & 0x80000000 ) == 0x80000000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                val = val >> 14;		//val=val*(4/65536)
                //val =val*VAFE.uiscal.BIT.I_SCALE;
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.I_SCALE );
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.U_SCALE );
                *ptr = ( val % 100000000 ) / 10000000;		// (xxxxx.xxx) VA
                *ptr = *ptr << 4;
                *ptr |= ( val % 10000000 ) / 1000000;
                *ptr = *ptr << 4;
                *ptr |= ( val % 1000000 ) / 100000;
                *ptr = *ptr << 4;
                *ptr |= ( val % 100000 ) / 10000;
                *ptr = *ptr << 4;
                *ptr |= ( val % 10000 ) / 1000;
                *ptr = *ptr << 4;
                *ptr |= ( val % 1000 ) / 100;
                *ptr = *ptr << 4;
                *ptr |= ( val % 100 ) / 10;
                *ptr = *ptr << 4;
                *ptr |= ( val % 10 );

            }
        }
        break;
        case	Sa:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val = Rd_Measure_Parameter( ( uint16_t )P3_SmeanA, ( uint16_t )P3_SmeanALSB );
                if ( ( val & 0x80000000 ) == 0x80000000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                if ( VAFE.id != AT90E32AS )
                {
                    val = val >> 8;		//
                }
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.I_SCALE );
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.U_SCALE );
                //ptr =&VAFE.RMS[Sa];
                Calculate_Power( ptr, val );
            }
            if ( ( VAFE.id == AT90E25 ) || ( VAFE.id == AT90E24 ) || ( VAFE.id == AT90E23 ) )
            {
                val = Read_AFE_1Reg( Smean );
                if ( ( val & 0x8000 ) == 0x8000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                val = ( val & 0x7FFF );
                val = val << 8;	//*256
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.I_SCALE );
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.U_SCALE );
                //ptr =&VAFE.RMS[Sa];
                Calculate_Power( ptr, val );
            }
        }
        break;
        case	Sb:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val = Rd_Measure_Parameter( ( uint16_t )P3_SmeanB, ( uint16_t )P3_SmeanBLSB );
                if ( ( val & 0x80000000 ) == 0x80000000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                if ( VAFE.id != AT90E32AS )
                {
                    val = val >> 8;		//
                }
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.I_SCALE );
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.U_SCALE );
                //ptr =&VAFE.RMS[Sb];
                Calculate_Power( ptr, val );
            }
        }
        break;
        case	Sn:
        {
            if ( ( VAFE.id == AT90E25 ) || ( VAFE.id == AT90E24 ) || ( VAFE.id == AT90E23 ) )
            {
                val = Read_AFE_1Reg( Smean2 );
                if ( ( val & 0x8000 ) == 0x8000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                val = ( val & 0x7FFF );
                val = val << 8;	//*256
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.I_SCALE );
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.U_SCALE );
                //ptr =&VAFE.RMS[Sn];
                Calculate_Power( ptr, val );
            }
        }
        break;
        case	Sc:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val = Rd_Measure_Parameter( ( uint16_t )P3_SmeanC, ( uint16_t )P3_SmeanCLSB );
                if ( ( val & 0x80000000 ) == 0x80000000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                if ( VAFE.id != AT90E32AS )
                {
                    val = val >> 8;		//
                }
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.I_SCALE );
                val = Calculate_V_I_Mul_Scal( val, VAFE.uiscal.BIT.U_SCALE );
                //ptr =&VAFE.RMS[Sc];
                Calculate_Power( ptr, val );
            }
        }
        break;
        case	PFt:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val	= Read_AFE_1Reg( ( uint16_t )P3_PFmeanT );
                if ( ( val & 0x8000 ) == 0x8000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                val = ( val & 0x7FFF );
                //ptr =&VAFE.RMS[PFt];
                Calculate_PowerFactor( ptr, val );
            }
        }
        break;
        case	PFa:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val	= Read_AFE_1Reg( ( uint16_t )P3_PFmeanA );
                if ( ( val & 0x8000 ) == 0x8000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                val = ( val & 0x7FFF );
                //ptr =&VAFE.RMS[PFa];
                Calculate_PowerFactor( ptr, val );
            }
            if ( ( VAFE.id == AT90E25 ) || ( VAFE.id == AT90E24 ) || ( VAFE.id == AT90E23 ) )
            {
                val	= Read_AFE_1Reg( ( uint16_t )PowerF );
                if ( ( val & 0x8000 ) == 0x8000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                val = ( val & 0x7FFF );
                //ptr =&VAFE.RMS[PFa];
                Calculate_PowerFactor( ptr, val );
            }
        }
        break;
        case	PFb:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val	= Read_AFE_1Reg( ( uint16_t )P3_PFmeanB );
                if ( ( val & 0x8000 ) == 0x8000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                val = ( val & 0x7FFF );
                //ptr =&VAFE.RMS[PFb];
                Calculate_PowerFactor( ptr, val );
            }
        }
        break;
        case	PFn:
        {
            if ( ( VAFE.id == AT90E25 ) || ( VAFE.id == AT90E24 ) || ( VAFE.id == AT90E23 ) )
            {
                val	= Read_AFE_1Reg( ( uint16_t )PowerF2 );
                if ( ( val & 0x8000 ) == 0x8000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                val = ( val & 0x7FFF );
                //ptr =&VAFE.RMS[PFn];
                Calculate_PowerFactor( ptr, val );
            }
        }
        break;
        case	PFc:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val	= Read_AFE_1Reg( ( uint16_t )P3_PFmeanC );
                if ( ( val & 0x8000 ) == 0x8000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                val = ( val & 0x7FFF );
                //ptr =&VAFE.RMS[PFc];
                Calculate_PowerFactor( ptr, val );
            }
        }
        break;
        case	Frq:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val	= Read_AFE_1Reg( ( uint16_t )P3_Freq );
                error_type = 1;
                //ptr =&VAFE.RMS[Frq];
                Calculate_Frequency( ptr, val );
            }
            if ( ( VAFE.id == AT90E25 ) || ( VAFE.id == AT90E24 ) || ( VAFE.id == AT90E23 ) )
            {
                val	= Read_AFE_1Reg( ( uint16_t )Freq );
                error_type = 1;
                //ptr =&VAFE.RMS[Frq];
                Calculate_Frequency( ptr, val );
            }
        }
        break;
        case	Pha:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val	= Read_AFE_1Reg( ( uint16_t )P3_PangleA );
                if ( ( val & 0x8000 ) == 0x8000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                val = ( val & 0x7FFF );
                //ptr =&VAFE.RMS[Pha];
                Calculate_angle( ptr, val );
            }
            if ( ( VAFE.id == AT90E25 ) || ( VAFE.id == AT90E24 ) || ( VAFE.id == AT90E23 ) )
            {
                val	= Read_AFE_1Reg( ( uint16_t )Pangle );
                if ( ( val & 0x8000 ) == 0x8000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                val = ( val & 0x7FFF );
                //ptr =&VAFE.RMS[Pha];
                Calculate_angle( ptr, val );
            }
        }
        break;
        case	Phb:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val	= Read_AFE_1Reg( ( uint16_t )P3_PangleB );
                if ( ( val & 0x8000 ) == 0x8000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                val = ( val & 0x7FFF );
                //ptr =&VAFE.RMS[Phb];
                Calculate_angle( ptr, val );
            }
        }
        break;
        case	Phn:
        {
            if ( ( VAFE.id == AT90E25 ) || ( VAFE.id == AT90E24 ) || ( VAFE.id == AT90E23 ) )
            {
                val	= Read_AFE_1Reg( ( uint16_t )Pangle2 );
                if ( ( val & 0x8000 ) == 0x8000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                val = ( val & 0x7FFF );
                //ptr =&VAFE.RMS[Phn];
                Calculate_angle( ptr, val );
            }
        }
        break;
        case	Phc:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                //val =Rd_Measure_Parameter((uint16_t)P3_PangleC,(uint16_t)P3_PangleC);
                //val =val>>16;		//
                val	= Read_AFE_1Reg( ( uint16_t )P3_PangleC );
                if ( ( val & 0x8000 ) == 0x8000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                val = ( val & 0x7FFF );
                //ptr =&VAFE.RMS[Phc];
                Calculate_angle( ptr, val );
            }
        }
        break;
        case	Temperature:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                //val =Rd_Measure_Parameter((uint16_t)P3_Temp,(uint16_t)P3_Temp);
                //val =val>>16;		//
                val	= Read_AFE_1Reg( ( uint16_t )P3_Temp );
                if ( ( val & 0x8000 ) == 0x8000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                val = ( val & 0x7FFF );
                //ptr =&VAFE.RMS[Temperature];
                Calculate_angle( ptr, val );
            }
        }
        break;
        case	UangleA:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val	= Read_AFE_1Reg( ( uint16_t )P3_UangleA );
                if ( ( val & 0x8000 ) == 0x8000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                val = ( val & 0x7FFF );
                //ptr =&VAFE.RMS[UangleA];
                Calculate_angle( ptr, val );
            }
        }
        break;
        case	UangleB:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val	= Read_AFE_1Reg( ( uint16_t )P3_UangleB );
                if ( ( val & 0x8000 ) == 0x8000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                val = ( val & 0x7FFF );
                //ptr =&VAFE.RMS[UangleB];
                Calculate_angle( ptr, val );
            }
        }
        break;
        case	UangleC:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A || VAFE.id == AT90E32AS )
            {
                val	= Read_AFE_1Reg( ( uint16_t )P3_UangleC );
                if ( ( val & 0x8000 ) == 0x8000 )
                {
                    val = ( ~val ) + 1;
                    error_type = 2;
                }
                else
                {
                    error_type = 1;
                }
                val = ( val & 0x7FFF );
                //ptr =&VAFE.RMS[UangleC];
                Calculate_angle( ptr, val );
            }
        }
        break;
        case	THDNUA:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A )
            {
                val	= Read_AFE_1Reg( ( uint16_t )P3_THDUA );

                //ptr =&VAFE.RMS[THDNUA];
                error_type = Calculate_THDNx( ptr, val );
            }
        }
        break;
        case	THDNUB:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A )
            {
                val	= Read_AFE_1Reg( ( uint16_t )P3_THDUB );

                //ptr =&VAFE.RMS[THDNUB];
                error_type = Calculate_THDNx( ptr, val );
            }
        }
        break;
        case	THDNUC:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A )
            {
                val	= Read_AFE_1Reg( ( uint16_t )P3_THDUC );

                //ptr =&VAFE.RMS[THDNUC];
                error_type = Calculate_THDNx( ptr, val );
            }
        }
        break;
        case	THDNIA:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A )
            {
                val	= Read_AFE_1Reg( ( uint16_t )P3_THDIA );

                //ptr =&VAFE.RMS[THDNIA];
                error_type = Calculate_THDNx( ptr, val );
            }
        }
        break;
        case	THDNIB:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A )
            {
                val	= Read_AFE_1Reg( ( uint16_t )P3_THDIB );

                //ptr =&VAFE.RMS[THDNIB];
                error_type = Calculate_THDNx( ptr, val );
            }
        }
        break;
        case	THDNIC:
        {
            if ( VAFE.id == AT90E36 || VAFE.id == AT90E36A
                    || VAFE.id == AT90E32 || VAFE.id == AT90E32A )
            {
                val	= Read_AFE_1Reg( ( uint16_t )P3_THDIC );

                //ptr =&VAFE.RMS[THDNIC];
                error_type = Calculate_THDNx( ptr, val );
            }
        }
        break;
        case P3_APenergyT:
        case P3_ANenergyT:
        case P3_RPenergyT:
        case P3_RNenergyT:
        case P3_SenergyA:
        case P3_SenergyB:
        case P3_SenergyC:
        case P3_APenergyA:
        case P3_APenergyB:
        case P3_APenergyC:
        case P3_ANenergyA:
        case P3_ANenergyB:
        case P3_ANenergyC:
        {
            // Energy registers are direct 16-bit reads.
            // The rms_id enum value matches the register address perfectly.
            *ptr = Read_AFE_1Reg((uint16_t)rms_id);
            error_type = 1; // Success
        }
        break;
        case	UPeak_A:
        {
            if ( VAFE.id == AT90E32AS )
            {
                val	= Read_AFE_1Reg( ( uint16_t )P3_UPeakA );	//UPeakA=val*UaGain/100*2^13

                //ptr =&VAFE.RMS[UPeak_A];
                error_type = Calculate_V_I_Peak( ptr, val, Ua );
            }
        }
        break;
        case	UPeak_B:
        {
            if ( VAFE.id == AT90E32AS )
            {
                val	= Read_AFE_1Reg( ( uint16_t )P3_UPeakB );	//UPeakB=val*UbGain/100*2^13

                //ptr =&VAFE.RMS[UPeak_B];
                error_type = Calculate_V_I_Peak( ptr, val, Ub );
            }
        }
        break;
        case	UPeak_C:
        {
            if ( VAFE.id == AT90E32AS )
            {
                val	= Read_AFE_1Reg( ( uint16_t )P3_UPeakC );	//UPeakC=val*UcGain/100*2^13

                //ptr =&VAFE.RMS[UPeak_C];
                error_type = Calculate_V_I_Peak( ptr, val, Uc );
            }
        }
        break;
        case	IPeak_A:
        {
            if ( VAFE.id == AT90E32AS )
            {
                val	= Read_AFE_1Reg( ( uint16_t )P3_IPeakA );	//IPeakA=val*IaGain/1000*2^13

                //ptr =&VAFE.RMS[IPeak_A];
                error_type = Calculate_V_I_Peak( ptr, val, Ia );
            }
        }
        break;
        case	IPeak_B:
        {
            if ( VAFE.id == AT90E32AS )
            {
                val	= Read_AFE_1Reg( ( uint16_t )P3_IPeakB );	//IPeakB=val*IbGain/1000*2^13

                //ptr =&VAFE.RMS[IPeak_B];
                error_type = Calculate_V_I_Peak( ptr, val, Ib );
            }
        }
        break;
        case	IPeak_C:
        {
            if ( VAFE.id == AT90E32AS )
            {
                val	= Read_AFE_1Reg( ( uint16_t )P3_IPeakC );	//IPeakC=val*IcGain/1000*2^13

                //ptr =&VAFE.RMS[IPeak_C];
                error_type = Calculate_V_I_Peak( ptr, val, Ic );
            }
        }
        break;

        case	CNFStart:
        {
            if ( ( VAFE.id != AT90E25 ) && ( VAFE.id != AT90E24 ) && ( VAFE.id != AT90E23 ) && ( VAFE.id != AT90E32AS ) )
            {
                val = Read_AFE_1Reg( P3_ConfigStart );
                //ptr =&VAFE.RMS[CNFStart];
                *ptr = ( uint8_t )( val >> 8 );
                *ptr = *ptr << 8;
                *ptr |= ( uint8_t )( val );

                error_type = 1;
            }
        }
        break;
        case	CALStart:
        {
            val = 0;
            if ( VAFE.id == AT90E25 || VAFE.id == AT90E24 || VAFE.id == AT90E23 )
            {
                val = Read_AFE_1Reg( CalStart );
            }
            else
            {
                if ( VAFE.id != AT90E32AS )
                {
                    val = Read_AFE_1Reg( P3_CalStart );
                }
            }
            //ptr =&VAFE.RMS[CALStart];
            *ptr = ( uint8_t )( val >> 8 );
            *ptr = *ptr << 8;
            *ptr |= ( uint8_t )( val );

            error_type = 1;
        }
        break;
        case	HMStart:
        {
            if ( ( VAFE.id != AT90E25 ) && ( VAFE.id != AT90E24 ) && ( VAFE.id != AT90E23 ) && ( VAFE.id != AT90E32AS ) )
            {
                val = Read_AFE_1Reg( P3_HarmStart );
                //ptr =&VAFE.RMS[HMStart];
                *ptr = ( uint8_t )( val >> 8 );
                *ptr = *ptr << 8;
                *ptr |= ( uint8_t )( val );

                error_type = 1;
            }
        }
        break;
        case	ADJStart:
        {
            val = 0;
            if ( VAFE.id == AT90E25 || VAFE.id == AT90E24 || VAFE.id == AT90E23  )
            {
                val = Read_AFE_1Reg( AdjStart );
            }
            else
            {
                if ( VAFE.id != AT90E32AS )
                {
                    val = Read_AFE_1Reg( P3_AdjStart );
                }
            }
            //ptr =&VAFE.RMS[ADJStart];
            *ptr = ( uint8_t )( val >> 8 );
            *ptr = *ptr << 8;
            *ptr |= ( uint8_t )( val );

            error_type = 1;
        }
        break;
        case	SYSStatus0:
        {
            if ( VAFE.id == AT90E25 || VAFE.id == AT90E24 || VAFE.id == AT90E23  )
            {
                *ptr = Read_AFE_1Reg( SysStatus );
            }
            else
            {
                if ( VAFE.id == AT90E32AS )
                {
                    *ptr = Read_AFE_1Reg( P3_2AS_EMMState0 );
                }
                else
                {
                    *ptr = Read_AFE_1Reg( P3_SysStatus0 );
                }
            }
            error_type = 1;
        }
        break;
        case	SYSStatus1:
        {
            if ( VAFE.id == AT90E32AS )
            {
                *ptr = Read_AFE_1Reg( P3_2AS_EMMState1 );
            }
            else
            {
                if ( ( VAFE.id != AT90E25 ) && ( VAFE.id != AT90E24 ) && ( VAFE.id != AT90E23 ) )
                {
                    *ptr = Read_AFE_1Reg( P3_SysStatus1 );
                }
            }
            error_type = 1;
        }
        break;
        case	FUNCEn0:
        {
            if ( ( VAFE.id == AT90E25 ) || ( VAFE.id == AT90E24 ) || ( VAFE.id == AT90E23 ) )
            {
                val = Read_AFE_1Reg( FuncEn );
            }
            else
            {
                if ( VAFE.id == AT90E32AS )
                {
                    val = Read_AFE_1Reg( P3_2AS_EMMIntEn0 );
                }
                else
                {
                    val = Read_AFE_1Reg( P3_FuncEn0 );
                }
            }
            *ptr = val;
            error_type = 1;
        }
        break;
        case	FUNCEn1:
        {
            if ( ( VAFE.id != AT90E25 ) && ( VAFE.id != AT90E24 ) && ( VAFE.id != AT90E23 ) )
            {
                if ( VAFE.id == AT90E32AS )
                {
                    *ptr = Read_AFE_1Reg( P3_2AS_EMMIntEn1 );
                }
                else
                {
                    *ptr = Read_AFE_1Reg( P3_FuncEn1 );
                }
            }
            error_type = 1;
        }
        break;

    }
    if ( VAFE.id == 0 )
    {
        *ptr = 0;
    }

    return ( error_type );
}

//=========================================================
//decription	::	load afe calibration parameter from eeprom
//function		::	Load_AFE_Cal_Para_From_Eprom
//Input			::	none
//Output		::	none
//call			::	RdE2DataCRC,CMD_Wr_AFE_Reg
//effect		::	VAFE.RMS[x]
//=========================================================
void	Load_AFE_Cal_Para_From_Eprom( void )
{
    /*
    uint32_t    i, j;
    uint8_t buff[16];

    VAFE.dft_scale.BIT.DFT_AI = 1;
    VAFE.dft_scale.BIT.DFT_BI = 1;
    VAFE.dft_scale.BIT.DFT_CI = 1;
    VAFE.dft_scale.BIT.DFT_AV = 1;
    VAFE.dft_scale.BIT.DFT_BV = 1;
    VAFE.dft_scale.BIT.DFT_CV = 1;
    VAFE.thd_status = IsFailed;
    VAFE.thd_timer = 0;

    if ( ( VAFE.id == AT90E25 ) || ( VAFE.id == AT90E24 ) || ( VAFE.id == AT90E23 ) )
    {
        EEPROMreader( E2_AT90E2x_UIScal, ( uint8_t * )( &VAFE.uiscal.HFWORD ), 2 );
    }
    else
    {
        EEPROMreader( E2_AT90E3x_UIScal, ( uint8_t * )( &VAFE.uiscal.HFWORD ), 2 );
    }
    if ( ( VAFE.uiscal.BIT.U_SCALE ) > 8 || ( VAFE.uiscal.BIT.U_SCALE ==0) )
    {
        VAFE.uiscal.BIT.U_SCALE = 4;
    }
    if ( ( VAFE.uiscal.BIT.I_SCALE ) > 8 || ( VAFE.uiscal.BIT.I_SCALE ==0) )
    {
        VAFE.uiscal.BIT.I_SCALE = 5;
    }

    for ( i = 0; i < RMS_Num_Max; i++ )
    {
        VAFE.RMS[i] = 0;
    }

    if ( ( VAFE.id == AT90E25 ) || ( VAFE.id == AT90E24 ) || ( VAFE.id == AT90E23 ) )
    {
        for ( i = 0; i < ( AFE90E2x_cmd_reg_E2_NumMax / 7 ); i++ )
        {
            EEPROMreader( afe90e2x_cmd_reg_e2adr_tbl[i * 7].e2adr, ( uint8_t * )( &buff[0] ), 14 );
            //COPYBYTEDATA((uint8_t *)(&buff[0]),(uint8_t *)(&VAFE.test[0]),14);
            for ( j = 0; j < 7; j++ )
            {
                CMD_Wr_AFE_Reg( ( uint8_t * )( &buff[0] ) + ( uint16_t )( j << 1 ), afe90e2x_cmd_reg_e2adr_tbl[( i * 7 ) + j].regadr );
            }
        }
        if ( ( i * 7 ) < AFE90E2x_cmd_reg_E2_NumMax )
        {
            EEPROMreader( afe90e2x_cmd_reg_e2adr_tbl[( i << 3 ) - i].e2adr, ( uint8_t * )( &buff[0] ), ( AFE90E2x_cmd_reg_E2_NumMax - ( i * 7 ) ) << 1 );
            for ( j = 0; j < ( AFE90E2x_cmd_reg_E2_NumMax - ( i * 7 ) ); j++ )
            {
                CMD_Wr_AFE_Reg( ( uint8_t * )( &buff[0] ) + ( uint16_t )( j << 1 ), afe90e2x_cmd_reg_e2adr_tbl[( i * 7 ) + j].regadr );
            }
        }
    }
    else
    {
        if ( VAFE.id == AT90E32AS )
        {
            buff[0] = 0xAA;
            buff[1] = 0x55;
            CMD_Wr_AFE_Reg( &buff[0], P3_2AS_CfgRegAccEn );
        }

        for ( i = 0; i < ( AFE90E3x_cmd_reg_E2_NumMax / 8 ); i++ )
        {
            EEPROMreader( afe90e3x_cmd_reg_e2adr_tbl[i * 8].e2adr, ( uint8_t * )( &buff[0] ), 16 );
            for ( j = 0; j < 8; j++ )
            {
                CMD_Wr_AFE_Reg( ( uint8_t * )( &buff[0] ) + ( uint16_t )( j << 1 ), afe90e3x_cmd_reg_e2adr_tbl[( i * 8 ) + j].regadr );
            }
        }
        if ( ( i * 8 ) < AFE90E3x_cmd_reg_E2_NumMax )
        {
            EEPROMreader( afe90e3x_cmd_reg_e2adr_tbl[( i << 3 )].e2adr, ( uint8_t * )( &buff[0] ), ( AFE90E3x_cmd_reg_E2_NumMax - ( i * 8 ) ) << 1 );
            for ( j = 0; j < ( AFE90E3x_cmd_reg_E2_NumMax - ( i * 8 ) ); j++ )
            {
                CMD_Wr_AFE_Reg( ( uint8_t * )( &buff[0] ) + ( uint16_t )( j << 1 ), afe90e3x_cmd_reg_e2adr_tbl[( i * 8 ) + j].regadr );
            }
        }
    }
     */
}
//=========================================================
//decription	::	configure AFE
//function		::	Configure_AFE
//Input			::	afe_modify
//Output		::	1:success,2:failed
//call			::	Write_Calibration_Reg,Export_Calbration_Reg_To_Eprom
//effect		::	none
//=========================================================
uint32_t	Configure_AFE( CONF_Str	afe_conf )
{
	uint32_t	i;
	uint64_t	m;
	//------------configure default value----------------------------
	Write_Calibration_Reg( P3_ConfigStart,Calibration_Status);
	Write_Calibration_Reg( P3_CalStart,Calibration_Status );
	Write_Calibration_Reg( P3_HarmStart,Calibration_Status );
	Write_Calibration_Reg( P3_AdjStart,Calibration_Status );
    
    SYSTICK_DelayMs(5);
	if ( VAFE.id == AT90E32AS )
	{
		Write_Calibration_Reg( P3_ChannelMapI,0x0210);
		Write_Calibration_Reg( P3_ChannelMapU,0x0654);
		Write_Calibration_Reg( P3_MeterEn,0xFF);
		Write_Calibration_Reg( P3_2AS_CfgRegAccEn,0x55AA);
	
		Write_Calibration_Reg( P3_UGainA,0x8000);
		Write_Calibration_Reg( P3_UGainB,0x8000);
		Write_Calibration_Reg( P3_UGainC,0x8000);
		Write_Calibration_Reg( P3_IGainA,0x8000);
		Write_Calibration_Reg( P3_IGainB,0x8000);
		Write_Calibration_Reg( P3_IGainC,0x8000);		
	} 
	if( VAFE.id == AT90E32A || VAFE.id == AT90E32 || VAFE.id == AT90E36A || VAFE.id == AT90E36)
	{
		// Write_Calibration_Reg( P3_UGainA,0xCE40);
		// Write_Calibration_Reg( P3_UGainB,0xCE40);
		// Write_Calibration_Reg( P3_UGainC,0xCE40);
		// Write_Calibration_Reg( P3_IGainA,0x7530);
		// Write_Calibration_Reg( P3_IGainB,0x7530);
		// Write_Calibration_Reg( P3_IGainC,0x7530);

//        Write_Calibration_Reg( P3_UGainA,0xCE00);
        Write_Calibration_Reg( P3_UGainA,0x8EEF);
		Write_Calibration_Reg( P3_UGainB,0xCE00);
		Write_Calibration_Reg( P3_UGainC,0xCE00);
		Write_Calibration_Reg( P3_IGainA,0x71CC);
		Write_Calibration_Reg( P3_IGainB,0x7500);
		Write_Calibration_Reg( P3_IGainC,0x7500);
	}
	Write_Calibration_Reg( P3_UOffsetA,0x0000);
	Write_Calibration_Reg( P3_IOffsetA,0x0000);
	Write_Calibration_Reg( P3_UOffsetB,0x0000);
	Write_Calibration_Reg( P3_IOffsetB,0x0000);
	Write_Calibration_Reg( P3_UOffsetC,0x0000);
	Write_Calibration_Reg( P3_IOffsetC,0x0000);
	for( i=0; i<12;i++ )
	{
		Write_Calibration_Reg( P3_POffsetA+i,0x0000);
	}		
	
	i =0x0087;			//MMode0 default value
	if( VAFE_MODIFY.conf.mt==2 )
	{
		i |=(1<<8);		//meter type is 3p3w
	}
	if( VAFE_MODIFY.conf.frequency==0x6000 )
	{
		i |=(1<<12);		//voltage frequency is 60Hz
	}
	Write_Calibration_Reg( P3_MMode0,(uint16_t)i );	//
	
	i =0x0000;			//MMode1 default value
	if( VAFE_MODIFY.conf.pga==2 )
	{
		i |=(1<<14);		//pga =2
	}
	if( VAFE_MODIFY.conf.pga==4 )
	{
		i |=(1<<15);		//pga =4
	}	
	if( VAFE_MODIFY.conf.pga==8 )
	{
		i |=(3<<14);		//pga =8
	}
    Write_Calibration_Reg( P3_MMode1,(uint16_t)i );	//
	
	//Export_Calbration_Reg_To_Eprom();		//write default to eeprom
		
	i =bcd_4byte_to_hex( afe_conf.pstart );
	i =i*10000;			//1 LSB =0.00032 W
	i =i>>5;	
	Write_Calibration_Reg( P3_PStartTh,(uint16_t)i );	//
	i =bcd_4byte_to_hex( afe_conf.qstart );
	i =i*10000;			//1 LSB =0.00032 W
	i =i>>5;
	Write_Calibration_Reg( P3_QStartTh,(uint16_t)i );	//
	i =bcd_4byte_to_hex( afe_conf.sstart );
	i =i*10000;			//1 LSB =0.00032 W
	i =i>>5;
	Write_Calibration_Reg( P3_SStartTh,(uint16_t)i );	//
	
	VAFE.uiscal.BIT.I_SCALE =(uint16_t)(VAFE_MODIFY.conf.i_scale);
	VAFE.uiscal.BIT.U_SCALE =(uint16_t)(VAFE_MODIFY.conf.u_scale);
	//EEPROMwriter( E2_AT90E3x_UIScal,(uint8_t *)(&(VAFE.uiscal.HFWORD)),2 );	
	//-----------configure plconst-----------------------------------
	i =afe_conf.mc;	
	if( i==0 )
	{
		i =3200;
	}
	m =(uint64_t)(i);
	m =450000000000/m;
	switch( afe_conf.u_scale )
	{
		case	0:
		{
			m =m<<4;		//u/16, then const*16
		}
		break;
		case	1:
		{
			m =m<<3;
		}
		break;
		case	2:
		{
			m =m<<2;
		}
		break;
		case	3:
		{
			m =m<<1;
		}
		break;
		case	5:
		{
			m =m>>1;	//u*2 then const/2	
		}
		break;
		case	6:
		{
			m =m>>2;	
		}
		break;
		case	7:
		{
			m =m>>3;	
		}
		break;
		case	8:
		{
			m =m>>4;	
		}
		break;		
	}
	switch( afe_conf.i_scale )
	{
		case	0:
		{
			m =m<<4;		//u/16, then const*16
		}
		break;
		case	1:
		{
			m =m<<3;
		}
		break;
		case	2:
		{
			m =m<<2;
		}
		break;
		case	3:
		{
			m =m<<1;
		}
		break;
		case	5:
		{
			m =m>>1;	//u*2 then const/2	
		}
		break;
		case	6:
		{
			m =m>>2;	
		}
		break;
		case	7:
		{
			m =m>>3;	
		}
		break;
		case	8:
		{
			m =m>>4;	
		}
		break;		
	}	
	i =(uint32_t)(m);	
	Write_Calibration_Reg( P3_PLConstH,(uint16_t)(i>>16) );
	Write_Calibration_Reg( P3_PLConstL,(uint16_t)(i&0xFFFF) );
	__NOP();
	__NOP();
	
	return(1);
}
//=========================================================
//decription	::	Calibration AFE
//function		::	Calibration_AFE
//Input			::	afe_modify
//Output		::	1:success,2:failed
//call			::	Rd_Measure_Parameter,Calculate_V_I_Mul_Scal
//					Write_Calibration_Reg,sin_angle,cos_angle
//effect		::	none
//=========================================================
uint32_t	Calibration_AFE( AFE_MODIFY_Str	afe_modify )
{
	uint32_t	i;
	uint32_t	gain,k;
	uint64_t	val,m;
	float   psin,pcos;	
    __NOP();
    __NOP();
	//----------calibration voltage----------------------------------
	switch(afe_modify.phase_id)
	{
		case	Phase_A:
		{			
			k =afe_modify.phase_a.urms*256;		//1 LSB=0.01V/256			
			val	=(uint64_t)Rd_Measure_Parameter( P3_UrmsA, P3_UrmsALSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_UrmsA, P3_UrmsALSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_UrmsA, P3_UrmsALSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_UrmsA, P3_UrmsALSB);
			val =val>>10;
			val =Calculate_V_I_Mul_Scal(val,afe_modify.conf.u_scale);
			gain =Read_AFE_1Reg((uint16_t)P3_UGainA);
			m=(uint64_t)k;
			m =((m*gain)/val);
			gain =(uint32_t)(m);			
			if( Write_Calibration_Reg( P3_UGainA,gain)==2 )
			{
				return(2);
			}			
		}
		break;
		case	Phase_B:
		{
			k =afe_modify.phase_b.urms*256;		//1 LSB=0.01V/256
			val	=(uint64_t)Rd_Measure_Parameter( P3_UrmsB, P3_UrmsBLSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_UrmsB, P3_UrmsBLSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_UrmsB, P3_UrmsBLSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_UrmsB, P3_UrmsBLSB);	
			val =val>>10;
			val =Calculate_V_I_Mul_Scal(val,afe_modify.conf.u_scale);
			gain =Read_AFE_1Reg((uint16_t)P3_UGainB);
			m =k;
			m =((m*gain)/val);//VAFE.uiscal.BIT.U_SCALE;
			gain =(uint32_t)(m);
			if( Write_Calibration_Reg( P3_UGainB,gain)==2 )
			{
				return(2);
			}
		}
		break;
		case	Phase_C:
		{
			k =afe_modify.phase_c.urms*256;		//1 LSB=0.01V/256
			val	=(uint64_t)Rd_Measure_Parameter( P3_UrmsC, P3_UrmsCLSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_UrmsC, P3_UrmsCLSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_UrmsC, P3_UrmsCLSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_UrmsC, P3_UrmsCLSB);
			val =val>>10;
			val =Calculate_V_I_Mul_Scal(val,afe_modify.conf.u_scale);
			gain =Read_AFE_1Reg((uint16_t)P3_UGainC);
			m =k;
			m =((m*gain)/val);//VAFE.uiscal.BIT.U_SCALE;
			gain =(uint32_t)(m);	
			if( Write_Calibration_Reg( P3_UGainC,gain)==2 )
			{
				return(2);
			}
		}
		break;
		case	Phase_T:
		{
			k =afe_modify.phase_a.urms*256;		//1 LSB=0.01V/256
			val	=(uint64_t)Rd_Measure_Parameter( P3_UrmsA, P3_UrmsALSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_UrmsA, P3_UrmsALSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_UrmsA, P3_UrmsALSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_UrmsA, P3_UrmsALSB);
			val =val>>10;
			val =Calculate_V_I_Mul_Scal(val,afe_modify.conf.u_scale);
			gain =Read_AFE_1Reg((uint16_t)P3_UGainA);
			m=(uint64_t)k;
			m =((m*gain)/val);//VAFE.uiscal.BIT.U_SCALE;
			gain =(uint32_t)(m);
			if( Write_Calibration_Reg( P3_UGainA,gain)==2 )
			{
				return(2);
			}
			k =afe_modify.phase_b.urms*256;		//1 LSB=0.01V/256
			val	=(uint64_t)Rd_Measure_Parameter( P3_UrmsB, P3_UrmsBLSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_UrmsB, P3_UrmsBLSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_UrmsB, P3_UrmsBLSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_UrmsB, P3_UrmsBLSB);	
			val =val>>10;
			val =Calculate_V_I_Mul_Scal(val,afe_modify.conf.u_scale);
			gain =Read_AFE_1Reg((uint16_t)P3_UGainB);
			m =k;
			m =((m*gain)/val);//VAFE.uiscal.BIT.U_SCALE;
			gain =(uint32_t)(m);
			if( Write_Calibration_Reg( P3_UGainB,gain)==2 )
			{
				return(2);
			}
			k =afe_modify.phase_c.urms*256;		//1 LSB=0.01V/256
			val	=(uint64_t)Rd_Measure_Parameter( P3_UrmsC, P3_UrmsCLSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_UrmsC, P3_UrmsCLSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_UrmsC, P3_UrmsCLSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_UrmsC, P3_UrmsCLSB);
			val =val>>10;
			val =Calculate_V_I_Mul_Scal(val,afe_modify.conf.u_scale);
			gain =Read_AFE_1Reg((uint16_t)P3_UGainC);
			m =k;
			m =((m*gain)/val);//VAFE.uiscal.BIT.U_SCALE;
			gain =(uint32_t)(m);	
			if( Write_Calibration_Reg( P3_UGainC,gain)==2 )
			{
				return(2);
			}
		}
		break;
	}	
	//----------calibration current----------------------------------
	switch( afe_modify.phase_id )
	{
		case	Phase_A:
		{					
			k =afe_modify.phase_a.irms*256;		//1 LSB=0.001A/256			
			val	=(uint64_t)Rd_Measure_Parameter( P3_IrmsA, P3_IrmsALSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_IrmsA, P3_IrmsALSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_IrmsA, P3_IrmsALSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_IrmsA, P3_IrmsALSB);
			val =val>>10;
			val =Calculate_V_I_Mul_Scal(val,afe_modify.conf.i_scale);
			gain =Read_AFE_1Reg((uint16_t)P3_IGainA);
			m =k;
			m =((m*gain)/val);//VAFE.uiscal.BIT.I_SCALE;
			gain =(uint32_t)(m);
			if( Write_Calibration_Reg( P3_IGainA,gain)==2 )
			{
				return(2);
			}
		}
		break;
		case	Phase_B:
		{
			k =afe_modify.phase_b.irms*256;		//1 LSB=0.001A/256
			val	=(uint64_t)Rd_Measure_Parameter( P3_IrmsB, P3_IrmsBLSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_IrmsB, P3_IrmsBLSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_IrmsB, P3_IrmsBLSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_IrmsB, P3_IrmsBLSB);
			val =val>>10;
			val =Calculate_V_I_Mul_Scal(val,afe_modify.conf.i_scale);
			gain =Read_AFE_1Reg((uint16_t)P3_IGainB);
			m =k;
			m =((m*gain)/val);//VAFE.uiscal.BIT.I_SCALE;
			gain =(uint32_t)(m);
			if( Write_Calibration_Reg( P3_IGainB,gain)==2 )
			{
				return(2);
			}
		}
		break;
		case	Phase_C:
		{
			k =afe_modify.phase_c.irms*256;		//1 LSB=0.001A/256
			val	=(uint64_t)Rd_Measure_Parameter( P3_IrmsC, P3_IrmsCLSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_IrmsC, P3_IrmsCLSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_IrmsC, P3_IrmsCLSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_IrmsC, P3_IrmsCLSB);
			val =val>>10;
			val =Calculate_V_I_Mul_Scal(val,afe_modify.conf.i_scale);
			gain =Read_AFE_1Reg((uint16_t)P3_IGainC);
			m =k;
			m =((m*gain)/val);//VAFE.uiscal.BIT.I_SCALE;
			gain =(uint32_t)(m);
			if( Write_Calibration_Reg( P3_IGainC,gain)==2 )
			{
				return(2);
			}
		}
		break;
		case	Phase_T:
		{
			k =afe_modify.phase_a.irms*256;		//1 LSB=0.001A/256
			val	=(uint64_t)Rd_Measure_Parameter( P3_IrmsA, P3_IrmsALSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_IrmsA, P3_IrmsALSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_IrmsA, P3_IrmsALSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_IrmsA, P3_IrmsALSB);
			val =val>>10;
			val =Calculate_V_I_Mul_Scal(val,afe_modify.conf.i_scale);
			gain =Read_AFE_1Reg((uint16_t)P3_IGainA);
			m =k;
			m =((m*gain)/val);//VAFE.uiscal.BIT.I_SCALE;
			gain =(uint32_t)(m);
			if( Write_Calibration_Reg( P3_IGainA,gain)==2 )
			{
				return(2);
			}
			k =afe_modify.phase_b.irms*256;		//1 LSB=0.001A/256
			val	=(uint64_t)Rd_Measure_Parameter( P3_IrmsB, P3_IrmsBLSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_IrmsB, P3_IrmsBLSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_IrmsB, P3_IrmsBLSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_IrmsB, P3_IrmsBLSB);
			val =val>>10;
			val =Calculate_V_I_Mul_Scal(val,afe_modify.conf.i_scale);
			gain =Read_AFE_1Reg((uint16_t)P3_IGainB);
			m =k;
			m =((m*gain)/val);//VAFE.uiscal.BIT.I_SCALE;
			gain =(uint32_t)(m);
			if( Write_Calibration_Reg( P3_IGainB,gain)==2 )
			{
				return(2);
			}
			k =afe_modify.phase_c.irms*256;		//1 LSB=0.001A/256
			val	=(uint64_t)Rd_Measure_Parameter( P3_IrmsC, P3_IrmsCLSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_IrmsC, P3_IrmsCLSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_IrmsC, P3_IrmsCLSB);
			val	+=(uint64_t)Rd_Measure_Parameter( P3_IrmsC, P3_IrmsCLSB);
			val =val>>10;
			val =Calculate_V_I_Mul_Scal(val,afe_modify.conf.i_scale);
			gain =Read_AFE_1Reg((uint16_t)P3_IGainC);
			m =k;
			m =((m*gain)/val);//VAFE.uiscal.BIT.I_SCALE;
			gain =(uint32_t)(m);
			if( Write_Calibration_Reg( P3_IGainC,gain)==2 )
			{
				return(2);
			}
			k =afe_modify.phase_b.irms*256;		//1 LSB=0.001A/256
			val	=(uint64_t)Read_AFE_1Reg( P3_IrmsN0 );
			val	+=(uint64_t)Read_AFE_1Reg( P3_IrmsN0 );
			val	+=(uint64_t)Read_AFE_1Reg( P3_IrmsN0 );
			val	+=(uint64_t)Read_AFE_1Reg( P3_IrmsN0 );
			val =val<<6;
			val =Calculate_V_I_Mul_Scal(val,afe_modify.conf.i_scale);
			gain =Read_AFE_1Reg((uint16_t)P3_IGainN);
			m =k;
			m =((m*gain)/val);//VAFE.uiscal.BIT.I_SCALE;
			gain =(uint32_t)(m);
			if( Write_Calibration_Reg( P3_IGainN,gain)==2 )
			{
				return(2);
			}
		}
		break;
	}	
	//----------calibration energy-----------------------------------
	if( VAFE.id == AT90E32AS )
	{
		gain =0x0;
	}
	else
	{
		gain =0xFFD3;
	}
	if( Write_Calibration_Reg( P3_PQGainA,gain)==2 )
	{
		return(2);
	}
	if( Write_Calibration_Reg( P3_PQGainB,gain)==2 )
	{
		return(2);
	}
	if( Write_Calibration_Reg( P3_PQGainC,gain)==2 )
	{
		return(2);
	}
	//----------calibration angle------------------------------------
	SYSTICK_DelayMs(500);//Delay_N_ms(500);

	switch( afe_modify.phase_id )
	{
		/*
		case	Phase_A:
		{			
			psin =(float)afe_modify.phase_a.angle;
			psin =psin/100;
			psin =sin_angle(psin);
			if(psin<0)
			{
				psin =-psin;
			}
			psin =psin*1000;
			k =(uint32_t)(psin);
			pcos =(float)(afe_modify.phase_a.angle);
			pcos =pcos/100;
			pcos =cos_angle(pcos);
			if(pcos<0)
			{
				pcos =-pcos;
			}
			pcos =pcos*100000000;
			i =(uint32_t)(pcos);
			k =(uint32_t)(pcos*1000);
			m =(uint64_t)Rd_Measure_Parameter( P3_PmeanA, P3_PmeanALSB);            
			m +=(uint64_t)Rd_Measure_Parameter( P3_PmeanA, P3_PmeanALSB);
			m +=(uint64_t)Rd_Measure_Parameter( P3_PmeanA, P3_PmeanALSB);
			m +=(uint64_t)Rd_Measure_Parameter( P3_PmeanA, P3_PmeanALSB);
            m =m>>2;
            if( m&0x80000000 )
            {
              m =~m;
              m +=1;
              m &=0x7FFFFFFF;
            }
			m =m>>8;
			val =(uint64_t)Rd_Measure_Parameter( P3_SmeanA, P3_SmeanALSB);
			val +=(uint64_t)Rd_Measure_Parameter( P3_SmeanA, P3_SmeanALSB);
			val +=(uint64_t)Rd_Measure_Parameter( P3_SmeanA, P3_SmeanALSB);
			val +=(uint64_t)Rd_Measure_Parameter( P3_SmeanA, P3_SmeanALSB);
			val =val>>10;
			m =(m*100000000)/val;	//*10^8
			if(i<m)
			{
				m =m-i;
				val =0x0;
			}
			else
			{
				m =i-m;
				val =0x8000;		
			}
			m =(m*10000)/k;
			if ( VAFE.id == AT90E32AS )
			{
				gain =(uint16_t)(m/141244);//151879);			//*10^-8
				if((m%141244)>70622)//75939)
				{
					gain++;
				}
			}
			else
			{
				gain =(uint16_t)(m/75140);//151879);			//*10^-8
				if((m%75140)>37570)//75939)
				{
					gain++;
				}				
			}
			if(val==0x8000)
			{
				gain |= 0x8000;
			}
			if( Write_Calibration_Reg( P3_PhiA,gain)==2 )
			{
				return(2);
			}	
		}
		break;
		*/
		
		case	Phase_A:
		{				
			pcos =(float)(afe_modify.phase_a.angle);
			pcos =pcos/100;
			pcos =cos_angle(pcos);
			if(pcos<0)
			{
				pcos =-pcos;
			}
            //k =(uint32_t)(pcos*1000);			//k=[10^3*cos(angle)]
			pcos =pcos*100000000;				
			i =(uint32_t)(pcos);				//i=[10^8*cos(angle)]
						
			m =(uint64_t)Rd_Measure_Parameter( P3_PmeanA, P3_PmeanALSB);            
			m +=(uint64_t)Rd_Measure_Parameter( P3_PmeanA, P3_PmeanALSB);
			//m +=(uint64_t)Rd_Measure_Parameter( P3_PmeanA, P3_PmeanALSB);
			//m +=(uint64_t)Rd_Measure_Parameter( P3_PmeanA, P3_PmeanALSB);
            m =m>>1;
            if( m&0x80000000 )
            {
              m =~m;
              m +=1;
              m &=0x7FFFFFFF;
            }
			m =m>>8;
			val =(uint64_t)Rd_Measure_Parameter( P3_SmeanA, P3_SmeanALSB);
			val +=(uint64_t)Rd_Measure_Parameter( P3_SmeanA, P3_SmeanALSB);
			//val +=(uint64_t)Rd_Measure_Parameter( P3_SmeanA, P3_SmeanALSB);
			//val +=(uint64_t)Rd_Measure_Parameter( P3_SmeanA, P3_SmeanALSB);
			val =val>>9;
			m =(m*100000000)/val;	//m=10^8*(p/s)
			//-----m=[(p/s)-cos(angle)]----------------
			if(i<m)
			{
				m =m-i;				
				val =0x0;
			}
			else
			{
				m =i-m;
				val =0x8000;		
			}
			//--------Err=[(p/s)-cos(angle)]/cos(angle)--------------
			m =(m*100)/(pcos/10000);
			//--------Phi=Err*2*376374/10000000----------------------
			if ( VAFE.id == AT90E32AS )
			{
				m =(m*376374);
			}
			else
			{
				m =(m*752748);
			}
			m =m/10000000;
			gain =(uint16_t)(m/10);			
			if((m%10)>5)
			{
				gain++;
			}
			if(val==0x8000)
			{
				gain |= 0x8000;
			}
			if( Write_Calibration_Reg( P3_PhiA,gain)==2 )
			{
				return(2);
			}	
		}
		break;
		
		case	Phase_B:
		{
			pcos =(float)(afe_modify.phase_b.angle);
			pcos =pcos/100;
			pcos =cos_angle(pcos);
			if(pcos<0)
			{
				pcos =-pcos;
			}
            //k =(uint32_t)(pcos*1000);			//k=[10^3*cos(angle)]
			pcos =pcos*100000000;				
			i =(uint32_t)(pcos);				//i=[10^8*cos(angle)]
						
			m =(uint64_t)Rd_Measure_Parameter( P3_PmeanB, P3_PmeanBLSB);            
			m +=(uint64_t)Rd_Measure_Parameter( P3_PmeanB, P3_PmeanBLSB);
			//m +=(uint64_t)Rd_Measure_Parameter( P3_PmeanB, P3_PmeanBLSB);
			//m +=(uint64_t)Rd_Measure_Parameter( P3_PmeanB, P3_PmeanBLSB);
            m =m>>1;
            if( m&0x80000000 )
            {
              m =~m;
              m +=1;
              m &=0x7FFFFFFF;
            }
			m =m>>8;
			val =(uint64_t)Rd_Measure_Parameter( P3_SmeanB, P3_SmeanBLSB);
			val +=(uint64_t)Rd_Measure_Parameter( P3_SmeanB, P3_SmeanBLSB);
			//val +=(uint64_t)Rd_Measure_Parameter( P3_SmeanB, P3_SmeanBLSB);
			//val +=(uint64_t)Rd_Measure_Parameter( P3_SmeanB, P3_SmeanBLSB);
			val =val>>9;
			m =(m*100000000)/val;	//m=10^8*(p/s)
			//-----m=[(p/s)-cos(angle)]----------------
			if(i<m)
			{
				m =m-i;				
				val =0x0;
			}
			else
			{
				m =i-m;
				val =0x8000;		
			}
			//--------Err=[(p/s)-cos(angle)]/cos(angle)--------------
			m =(m*100)/(pcos/10000);
			//--------Phi=Err*2*376374/10000000----------------------
			if ( VAFE.id == AT90E32AS )
			{
				m =(m*376374);
			}
			else
			{
				m =(m*752748);
			}
			m =m/10000000;
			gain =(uint16_t)(m/10);			
			if((m%10)>5)
			{
				gain++;
			}
			if(val==0x8000)
			{
				gain |= 0x8000;
			}
			if( Write_Calibration_Reg( P3_PhiB,gain)==2 )
			{
				return(2);
			}			
		}
		break;
		case	Phase_C:
		{
			pcos =(float)(afe_modify.phase_c.angle);
			pcos =pcos/100;
			pcos =cos_angle(pcos);
			if(pcos<0)
			{
				pcos =-pcos;
			}
            //k =(uint32_t)(pcos*1000);			//k=[10^3*cos(angle)]
			pcos =pcos*100000000;				
			i =(uint32_t)(pcos);				//i=[10^8*cos(angle)]
						
			m =(uint64_t)Rd_Measure_Parameter( P3_PmeanC, P3_PmeanCLSB);            
			m +=(uint64_t)Rd_Measure_Parameter( P3_PmeanC, P3_PmeanCLSB);
			//m +=(uint64_t)Rd_Measure_Parameter( P3_PmeanC, P3_PmeanCLSB);
			//m +=(uint64_t)Rd_Measure_Parameter( P3_PmeanC, P3_PmeanCLSB);
            m =m>>1;
            if( m&0x80000000 )
            {
              m =~m;
              m +=1;
              m &=0x7FFFFFFF;
            }
			m =m>>8;
			val =(uint64_t)Rd_Measure_Parameter( P3_SmeanC, P3_SmeanCLSB);
			val +=(uint64_t)Rd_Measure_Parameter( P3_SmeanC, P3_SmeanCLSB);
			//val +=(uint64_t)Rd_Measure_Parameter( P3_SmeanC, P3_SmeanCLSB);
			//val +=(uint64_t)Rd_Measure_Parameter( P3_SmeanC, P3_SmeanCLSB);
			val =val>>9;
			m =(m*100000000)/val;	//m=10^8*(p/s)
			//-----m=[(p/s)-cos(angle)]----------------
			if(i<m)
			{
				m =m-i;				
				val =0x0;
			}
			else
			{
				m =i-m;
				val =0x8000;		
			}
			//--------Err=[(p/s)-cos(angle)]/cos(angle)--------------
			m =(m*100)/(pcos/10000);
			//--------Phi=Err*2*376374/10000000----------------------
			if ( VAFE.id == AT90E32AS )
			{
				m =(m*376374);
			}
			else
			{
				m =(m*752748);
			}
			m =m/10000000;
			gain =(uint16_t)(m/10);			
			if((m%10)>5)
			{
				gain++;
			}
			if(val==0x8000)
			{
				gain |= 0x8000;
			}
			if( Write_Calibration_Reg( P3_PhiC,gain)==2 )
			{
				return(2);
			}				
		}
		break;
		case	Phase_T:
		{
			pcos =(float)(afe_modify.phase_a.angle);
			pcos =pcos/100;
			pcos =cos_angle(pcos);
			if(pcos<0)
			{
				pcos =-pcos;
			}
            //k =(uint32_t)(pcos*1000);			//k=[10^3*cos(angle)]
			pcos =pcos*100000000;				
			i =(uint32_t)(pcos);				//i=[10^8*cos(angle)]
						
			m =(uint64_t)Rd_Measure_Parameter( P3_PmeanA, P3_PmeanALSB);            
			m +=(uint64_t)Rd_Measure_Parameter( P3_PmeanA, P3_PmeanALSB);
			//m +=(uint64_t)Rd_Measure_Parameter( P3_PmeanA, P3_PmeanALSB);
			//m +=(uint64_t)Rd_Measure_Parameter( P3_PmeanA, P3_PmeanALSB);
            m =m>>1;
            if( m&0x80000000 )
            {
              m =~m;
              m +=1;
              m &=0x7FFFFFFF;
            }
			m =m>>8;
			val =(uint64_t)Rd_Measure_Parameter( P3_SmeanA, P3_SmeanALSB);
			val +=(uint64_t)Rd_Measure_Parameter( P3_SmeanA, P3_SmeanALSB);
			//val +=(uint64_t)Rd_Measure_Parameter( P3_SmeanA, P3_SmeanALSB);
			//val +=(uint64_t)Rd_Measure_Parameter( P3_SmeanA, P3_SmeanALSB);
			val =val>>9;
			m =(m*100000000)/val;	//m=10^8*(p/s)
			//-----m=[(p/s)-cos(angle)]----------------
			if(i<m)
			{
				m =m-i;				
				val =0x0;
			}
			else
			{
				m =i-m;
				val =0x8000;		
			}
			//--------Err=[(p/s)-cos(angle)]/cos(angle)--------------
			m =(m*100)/(pcos/10000);
			//--------Phi=Err*2*376374/10000000----------------------
			if ( VAFE.id == AT90E32AS )
			{
				m =(m*376374);
			}
			else
			{
				m =(m*752748);
			}
			m =m/10000000;
            gain =(uint16_t)(m/10);
			if((m%10)>5)
			{
				gain++;
			}
			if(val==0x8000)
			{
				gain |= 0x8000;
			}
			if( Write_Calibration_Reg( P3_PhiA,gain)==2 )
			{
				return(2);
			}	
			if(val==0x8000)
			{
				gain |= 0x8000;
			}
			
			pcos =(float)(afe_modify.phase_b.angle);
			pcos =pcos/100;
			pcos =cos_angle(pcos);
			if(pcos<0)
			{
				pcos =-pcos;
			}
            //k =(uint32_t)(pcos*1000);			//k=[10^3*cos(angle)]
			pcos =pcos*100000000;				
			i =(uint32_t)(pcos);				//i=[10^8*cos(angle)]
						
			m =(uint64_t)Rd_Measure_Parameter( P3_PmeanB, P3_PmeanBLSB);            
			m +=(uint64_t)Rd_Measure_Parameter( P3_PmeanB, P3_PmeanBLSB);
			//m +=(uint64_t)Rd_Measure_Parameter( P3_PmeanB, P3_PmeanBLSB);
			//m +=(uint64_t)Rd_Measure_Parameter( P3_PmeanB, P3_PmeanBLSB);
            m =m>>1;
            if( m&0x80000000 )
            {
              m =~m;
              m +=1;
              m &=0x7FFFFFFF;
            }
			m =m>>8;
			val =(uint64_t)Rd_Measure_Parameter( P3_SmeanB, P3_SmeanBLSB);
			val +=(uint64_t)Rd_Measure_Parameter( P3_SmeanB, P3_SmeanBLSB);
			//val +=(uint64_t)Rd_Measure_Parameter( P3_SmeanB, P3_SmeanBLSB);
			//val +=(uint64_t)Rd_Measure_Parameter( P3_SmeanB, P3_SmeanBLSB);
			val =val>>9;
			m =(m*100000000)/val;	//m=10^8*(p/s)
			//-----m=[(p/s)-cos(angle)]----------------
			if(i<m)
			{
				m =m-i;				
				val =0x0;
			}
			else
			{
				m =i-m;
				val =0x8000;		
			}
			//--------Err=[(p/s)-cos(angle)]/cos(angle)--------------
			m =(m*100)/(pcos/10000);
			//--------Phi=Err*2*376374/10000000----------------------
			if ( VAFE.id == AT90E32AS )
			{
				m =(m*376374);
			}
			else
			{
				m =(m*752748);
			}
			m =m/10000000;
			gain =(uint16_t)(m/10);			
			if((m%10)>5)
			{
				gain++;
			}
			if(val==0x8000)
			{
				gain |= 0x8000;
			}
			if( Write_Calibration_Reg( P3_PhiB,gain)==2 )
			{
				return(2);
			}
			
			pcos =(float)(afe_modify.phase_c.angle);
			pcos =pcos/100;
			pcos =cos_angle(pcos);
			if(pcos<0)
			{
				pcos =-pcos;
			}
            //k =(uint32_t)(pcos*1000);			//k=[10^3*cos(angle)]
			pcos =pcos*100000000;				
			i =(uint32_t)(pcos);				//i=[10^8*cos(angle)]
						
			m =(uint64_t)Rd_Measure_Parameter( P3_PmeanC, P3_PmeanCLSB);            
			m +=(uint64_t)Rd_Measure_Parameter( P3_PmeanC, P3_PmeanCLSB);
			//m +=(uint64_t)Rd_Measure_Parameter( P3_PmeanC, P3_PmeanCLSB);
			//m +=(uint64_t)Rd_Measure_Parameter( P3_PmeanC, P3_PmeanCLSB);
            m =m>>1;
            if( m&0x80000000 )
            {
              m =~m;
              m +=1;
              m &=0x7FFFFFFF;
            }
			m =m>>8;
			val =(uint64_t)Rd_Measure_Parameter( P3_SmeanC, P3_SmeanCLSB);
			val +=(uint64_t)Rd_Measure_Parameter( P3_SmeanC, P3_SmeanCLSB);
			//val +=(uint64_t)Rd_Measure_Parameter( P3_SmeanC, P3_SmeanCLSB);
			//val +=(uint64_t)Rd_Measure_Parameter( P3_SmeanC, P3_SmeanCLSB);
			val =val>>9;
			m =(m*100000000)/val;	//m=10^8*(p/s)
			//-----m=[(p/s)-cos(angle)]----------------
			if(i<m)
			{
				m =m-i;				
				val =0x0;
			}
			else
			{
				m =i-m;
				val =0x8000;		
			}
			//--------Err=[(p/s)-cos(angle)]/cos(angle)--------------
			m =(m*100)/(pcos/10000);
			//--------Phi=Err*2*376374/10000000----------------------
			if ( VAFE.id == AT90E32AS )
			{
				m =(m*376374);
			}
			else
			{
				m =(m*752748);
			}
			m =m/10000000;
			gain =(uint16_t)(m/10);			
			if((m%10)>5)
			{
				gain++;
			}
			if(val==0x8000)
			{
				gain |= 0x8000;
			}
			if( Write_Calibration_Reg( P3_PhiC,gain)==2 )
			{
				return(2);
			}			
		}
		break;
	}
    gain =Read_AFE_1Reg((uint16_t)P3_CS0);   
    Write_Calibration_Reg( P3_CS0,gain);
    gain =Read_AFE_1Reg((uint16_t)P3_CS1);   
    Write_Calibration_Reg( P3_CS1,gain);
    gain =Read_AFE_1Reg((uint16_t)P3_CS2);   
    Write_Calibration_Reg( P3_CS2,gain);
    gain =Read_AFE_1Reg((uint16_t)P3_CS3);   
    Write_Calibration_Reg( P3_CS3,gain);
		
	return(1);
}


//=========================================================
//decription	::	calibrate meter const
//function		::	cal_meter_const
//Input			::	ui_scale
//Output		::	meter const (hex)
//call			::	EEPROMread
//effect		::	none
//=========================================================
uint32_t	cal_meter_const( UI_SCALE_TYPE ui_scale )
{
	uint32_t	i;
	uint64_t	m;
	UI_SCALE_TYPE	k;
	//VIVI EEPROMreader( E2_AT90E3x_031_Register,(uint8_t *)(&i),2);
    i = 0;
	i =i<<16;
	//VIVI EEPROMreader( E2_AT90E3x_032_Register,(uint8_t *)(&i),2);
	m =(uint64_t)(i);
	m =450000000000/m;
	k =ui_scale;
	switch( k.BIT.U_SCALE )
	{
		case	0:
		{
			m =m<<4;		//u/16, then const*16
		}
		break;
		case	1:
		{
			m =m<<3;
		}
		break;
		case	2:
		{
			m =m<<2;
		}
		break;
		case	3:
		{
			m =m<<1;
		}
		break;
		case	5:
		{
			m =m>>1;	//u*2 then const/2	
		}
		break;
		case	6:
		{
			m =m>>2;	
		}
		break;
		case	7:
		{
			m =m>>3;	
		}
		break;
		case	8:
		{
			m =m>>4;	
		}
		break;		
	}
	switch( k.BIT.I_SCALE )
	{
		case	0:
		{
			m =m<<4;		//u/16, then const*16
		}
		break;
		case	1:
		{
			m =m<<3;
		}
		break;
		case	2:
		{
			m =m<<2;
		}
		break;
		case	3:
		{
			m =m<<1;
		}
		break;
		case	5:
		{
			m =m>>1;	//u*2 then const/2	
		}
		break;
		case	6:
		{
			m =m>>2;	
		}
		break;
		case	7:
		{
			m =m>>3;	
		}
		break;
		case	8:
		{
			m =m>>4;	
		}
		break;		
	}	
	return( (uint32_t)(m) );
}
//=========================================================
//decription	::	calibrate meter process
//function		::	Cal_Meter_Proc
//Input			::	regaddr,value
//Output		::	1:success,2:failed
//call			::	write_AFE_1Reg,EEPROMwriter
//effect		::	none
//=========================================================
void	Cal_Meter_Proc(void)
{
	switch ( VAFE_MODIFY.phase_id )
	{
		case	Phase_A:
		{
			VAFE_MODIFY.phase_a.urms =bcd_4byte_to_hex( VAFE_MODIFY.phase_a.urms );
			VAFE_MODIFY.phase_a.irms =bcd_4byte_to_hex( VAFE_MODIFY.phase_a.irms );
			VAFE_MODIFY.phase_a.angle =bcd_4byte_to_hex( VAFE_MODIFY.phase_a.angle );
		}
		break;
		case	Phase_B:
		{
			VAFE_MODIFY.phase_b.urms =bcd_4byte_to_hex( VAFE_MODIFY.phase_a.urms );
			VAFE_MODIFY.phase_b.irms =bcd_4byte_to_hex( VAFE_MODIFY.phase_a.irms );
			VAFE_MODIFY.phase_b.angle =bcd_4byte_to_hex( VAFE_MODIFY.phase_a.angle );
		}
		break;
		case	Phase_C:
		{
			VAFE_MODIFY.phase_c.urms =bcd_4byte_to_hex( VAFE_MODIFY.phase_a.urms );
			VAFE_MODIFY.phase_c.irms =bcd_4byte_to_hex( VAFE_MODIFY.phase_a.irms );
			VAFE_MODIFY.phase_c.angle =bcd_4byte_to_hex( VAFE_MODIFY.phase_a.angle );
		}
		break;
		case	Phase_T:
		{
			VAFE_MODIFY.phase_a.urms =bcd_4byte_to_hex( VAFE_MODIFY.phase_a.urms );
			VAFE_MODIFY.phase_a.irms =bcd_4byte_to_hex( VAFE_MODIFY.phase_a.irms );
			VAFE_MODIFY.phase_a.angle =bcd_4byte_to_hex( VAFE_MODIFY.phase_a.angle );							
			VAFE_MODIFY.phase_b.urms =bcd_4byte_to_hex( VAFE_MODIFY.phase_b.urms );
			VAFE_MODIFY.phase_b.irms =bcd_4byte_to_hex( VAFE_MODIFY.phase_b.irms );
			VAFE_MODIFY.phase_b.angle =bcd_4byte_to_hex( VAFE_MODIFY.phase_b.angle );							
			VAFE_MODIFY.phase_c.urms =bcd_4byte_to_hex( VAFE_MODIFY.phase_c.urms );
			VAFE_MODIFY.phase_c.irms =bcd_4byte_to_hex( VAFE_MODIFY.phase_c.irms );
			VAFE_MODIFY.phase_c.angle =bcd_4byte_to_hex( VAFE_MODIFY.phase_c.angle );
		}
		break;
		default:
			return;
	}
	Calibration_AFE( VAFE_MODIFY );	
}
//=========================================================
//decription	::	wrtie calibration register
//function		::	Write_Calibration_Reg
//Input			::	regaddr,value
//Output		::	1:success,2:failed
//call			::	write_AFE_1Reg,EEPROMwriter
//effect		::	none
//=========================================================
uint32_t	Write_Calibration_Reg(uint16_t regaddr,uint16_t	value)
{
    
	uint32_t	i,errortype;
	
    uint16_t	val;
	errortype =2;
	val =value;
			if( write_AFE_1Reg(regaddr,val) )
			{
				//if( EEPROMwriter( afe90e3x_cmd_reg_e2adr_tbl[i].e2adr,(uint8_t *)(&val),2)==2 )				
				{
					errortype =1;
				}
			}			
	


	return(errortype);	
}
//=========================================================
//decription	::	export afe calibration register data to eeprom
//function		::	Export_Calbration_Reg_To_Eprom
//Input			::	none
//Output		::	1:success,2:failed
//call			::	Read_AFE_1Reg,EEPROMwriter
//effect		::	none
//=========================================================
uint32_t	Export_Calbration_Reg_To_Eprom(void)
{
    /*
	uint16_t	i,j,val;
	
	for(i=0;i<AFE90E3x_config_reg_NumMax;i++)
	{
		for(j=0;j<AFE90E3x_cmd_reg_E2_NumMax;j++)
		{
			if( afe90e3x_cmd_reg_e2adr_tbl[j].regadr == afe90e3x_config_reg_adr_tbl[i] )
			{
				val =(uint16_t) (Read_AFE_1Reg( afe90e3x_config_reg_adr_tbl[i] ));
				if( EEPROMwriter( afe90e3x_cmd_reg_e2adr_tbl[j].e2adr,(uint8_t *)(&val),2)!=2 )
				{
					return(2);
				}				
				break;
			}
		}		
	}	
	for(i=0;i<AFE90E3x_modify_reg_NumMax;i++)
	{
		for(j=0;j<AFE90E3x_cmd_reg_E2_NumMax;j++)
		{
			if( afe90e3x_cmd_reg_e2adr_tbl[j].regadr == afe90e3x_modify_reg_adr_tbl[i] )
			{
				val =(uint16_t) (Read_AFE_1Reg( afe90e3x_modify_reg_adr_tbl[i] ));
				if( EEPROMwriter( afe90e3x_cmd_reg_e2adr_tbl[j].e2adr,(uint8_t *)(&val),2)!=2 )
				{
					return(2);
				}
				break;
			}
		}		
	}
    return(1);
     */
}
//===================================================================
//describe		::	get cos value
//function		::	cos_angle
//input			::	theta
//output		::	cos(theta)
//return		::  cos(theta)
//call			::	none
//effect		::	none
//cos(θ) =1-x^2/2!+x^4/4!-x^6/6!+x^8/8!
//		 =1-(x^2/2)*{1-(x^2/12)*[1-(x^2/30)*(1-x^2/56)]}
//    x=(θ/180)*pi
//===================================================================
float	cos_angle(float theta)
{
	float x;
	float m;
	x =(theta/180)*3.14159265;
	x =x*x;			//x =x^2
	
	m =1-x/56;		//1-x^2/56
	m =1-m*(x/30);	//1-(x^2/30)*[1-(x^2/56)]
	m =1-m*(x/12);	//1-(x^2/12)*[1-(x^2/30)*(1-(x^2/56))]
	m =1-m*(x/2);	//1-(x^2/2)*{1-(x^2/12)*[1-(x^2/30)*(1-(x^2/56))]}
	
	return(m);
}
//===================================================================
//describe		::	get sin value
//function		::	sin_angle
//input			::	theta
//output		::	cos(theta)
//return		::  cos(theta)
//call			::	none
//effect		::	none
//cos(θ) =x-x^3/3!+x^5/5!-x^7/7!+x^9/9!
//		 =x*{1-(x^2/6)*{1-(x^2/20)*[1-(x^2/42)*(1-x^2/72)]}}
//    x=(θ/180)*pi
//===================================================================
float	sin_angle(float theta)
{
	float x,a;
	float m;
	x =(theta/180)*3.14159265;
	a =x;
	x =x*x;			//x =x^2
	
	m =1-x/72;		//1-x^2/72
	m =1-m*(x/42);	//1-(x^2/42)*[1-(x^2/72)]
	m =1-m*(x/20);	//1-(x^2/20)*[1-(x^2/42)*(1-(x^2/72))]
	m =1-m*(x/6);	//1-(x^2/6)*{1-(x^2/20)*[1-(x^2/42)*(1-(x^2/72))]}
	m =a*m;			//x*{1-(x^2/6)*{1-(x^2/20)*[1-(x^2/42)*(1-(x^2/72))]}}
	
	return(m);
}







/// @cond 0
/**INDENT-OFF**/
#ifdef __cplusplus
}
#endif
/**INDENT-ON**/
/// @endcond

/**
 * \}
 */
