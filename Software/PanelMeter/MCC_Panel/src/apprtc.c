/*******************************************************************************
  MPLAB Harmony Application Source File
 *******************************************************************************/

#include "apprtc.h"
#include "definitions.h"

// *****************************************************************************
// *****************************************************************************
// Section: Global Data Definitions
// *****************************************************************************
// *****************************************************************************

APPRTC_DATA apprtcData;

// *****************************************************************************
// *****************************************************************************
// Section: Application Callback Functions
// *****************************************************************************
// *****************************************************************************

/*******************************************************************************
  Function:
    void APPRTC_Timer_Callback(RTC_TIMER32_INT_MASK intCause, uintptr_t context)

  Summary:
    RTC timer callback function

  Description:
    This function is called by the RTC peripheral when a timer interrupt occurs.
    It increments the tick counter and updates time/date values.
*/
void APPRTC_Timer_Callback(RTC_TIMER32_INT_MASK intCause, uintptr_t context) {
  if (intCause & RTC_TIMER32_INT_MASK_CMP0) {
    apprtcData.time_update_required = true;
  }
}

// *****************************************************************************
// *****************************************************************************
// Section: Local Helper Functions
// *****************************************************************************
// *****************************************************************************

// Convert decimal to BCD
static uint8_t dec_to_bcd(uint8_t val) {
  return ((val / 10) << 4) | (val % 10);
}

// Convert BCD to decimal
static uint8_t bcd_to_dec(uint8_t val) {
  return ((val >> 4) * 10) + (val & 0x0F);
}

// Check if a year is a leap year
static bool is_leap_year(uint8_t year) {
  // year is in format YY (e.g., 25 for 2025)
  // For years 2000-2099, the rule is simple: divisible by 4
  uint16_t full_year = 2000 + year;
  return (full_year % 4 == 0);
}

// Get the number of days in a given month
static uint8_t days_in_month(uint8_t month, uint8_t year) {
  const uint8_t days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  
  if (month < 1 || month > 12) {
    return 0;
  }
  
  uint8_t days_count = days[month - 1];
  
  // Adjust for leap year in February
  if (month == 2 && is_leap_year(year)) {
    days_count = 29;
  }
  
  return days_count;
}

// Calculate day of week (0 = Sunday, 6 = Saturday)
// Using Zeller's congruence algorithm
static uint8_t calculate_weekday(uint8_t day, uint8_t month, uint8_t year) {
  // Convert to full year (2000-2099)
  uint16_t y = 2000 + year;
  uint8_t m = month;
  
  // Adjust for January and February (treated as months 13 and 14 of previous year)
  if (m < 3) {
    m += 12;
    y--;
  }
  
  // Zeller's congruence
  uint16_t q = day;
  uint16_t K = y % 100;
  uint16_t J = y / 100;
  
  uint16_t h = (q + ((13 * (m + 1)) / 5) + K + (K / 4) + (J / 4) - (2 * J)) % 7;
  
  // Convert to our format (0 = Sunday)
  // Zeller's gives: 0 = Saturday, 1 = Sunday, etc.
  return (uint8_t)((h + 6) % 7);
}

// Increment date by one day
static void increment_date(void) {
  uint8_t day = bcd_to_dec(apprtcData.date.day);
  uint8_t month = bcd_to_dec(apprtcData.date.month);
  uint8_t year = bcd_to_dec(apprtcData.date.year);
  
  // Increment day
  day++;
  
  // Check if we need to roll over to next month
  uint8_t max_days = days_in_month(month, year);
  if (day > max_days) {
    day = 1;
    month++;
    
    // Check if we need to roll over to next year
    if (month > 12) {
      month = 1;
      year++;
      
      // Handle year overflow (after 2099, wrap to 2000)
      if (year > 99) {
        year = 0;
      }
    }
  }
  
  // Update weekday
  apprtcData.date.weekday = calculate_weekday(day, month, year);
  
  // Convert back to BCD and store
  apprtcData.date.day = dec_to_bcd(day);
  apprtcData.date.month = dec_to_bcd(month);
  apprtcData.date.year = dec_to_bcd(year);
}

// Increment time by one second
static void increment_time(void) {
  uint8_t seconds = bcd_to_dec(apprtcData.time.seconds);
  uint8_t minutes = bcd_to_dec(apprtcData.time.minutes);
  uint8_t hours = bcd_to_dec(apprtcData.time.hours);

  seconds++;
  if (seconds >= 60) {
    seconds = 0;
    minutes++;
    if (minutes >= 60) {
      minutes = 0;
      hours++;
      if (hours >= 24) {
        hours = 0;
        // Increment the date when a new day begins
        increment_date();
      }
    }
  }

  apprtcData.time.seconds = dec_to_bcd(seconds);
  apprtcData.time.minutes = dec_to_bcd(minutes);
  apprtcData.time.hours = dec_to_bcd(hours);
}

// *****************************************************************************
// *****************************************************************************
// Section: Application Initialization and State Machine Functions
// *****************************************************************************
// *****************************************************************************

void APPRTC_Initialize(void) {
  /* Place the App state machine in its initial state. */
  apprtcData.state = APPRTC_STATE_INIT;

  // Initialize with default time (14:30:00 in BCD)
  apprtcData.time.hours = 0x14;   // 14 hours (2 PM)
  apprtcData.time.minutes = 0x30; // 30 minutes
  apprtcData.time.seconds = 0x00; // 0 seconds

  // Initialize with default date (25-10-25 in BCD)
  apprtcData.date.day = 0x25;   // 25th
  apprtcData.date.month = 0x10; // October (10)
  apprtcData.date.year = 0x25;  // 2025
  
  // Calculate and set the correct weekday for October 25, 2025
  apprtcData.date.weekday = calculate_weekday(25, 10, 25); // Returns 6 (Saturday)

  apprtcData.rtc_initialized = false;
  apprtcData.tick_counter = 0;
  apprtcData.time_update_required = false;
}

void APPRTC_Tasks(void) {
  /* Check the application's current state. */
  switch (apprtcData.state) {
  /* Application's initial state. */
  case APPRTC_STATE_INIT: {
    bool appInitialized = true;

    if (appInitialized) {
      // Initialize RTC in Timer mode
      RTC_Timer32Start();

      // Register callback for 1-second periodic interrupt
      // RTC_Timer32CallbackRegister(APPRTC_Timer_Callback, (uintptr_t)NULL);

      // Enable 1-second periodic interrupt (assuming PER0 is configured for 1
      // second) RTC_Timer32InterruptEnable(RTC_TIMER32_INT_MASK_CMP0);

      apprtcData.rtc_initialized = true;
      apprtcData.state = APPRTC_STATE_SERVICE_TASKS;
    }
    break;
  }

  case APPRTC_STATE_SERVICE_TASKS: {
    // Check if 1 second has elapsed (flag set by system timer)
    if (apprtcData.time_update_required) {
      apprtcData.tick_counter++;
      increment_time();
      // apprtcData.time_update_required = false;
    }
    break;
  }

  default: {
    break;
  }
  }
}

/*******************************************************************************
  Function:
    void APPRTC_SetTime(uint8_t hours, uint8_t minutes, uint8_t seconds)
*/
void APPRTC_SetTime(uint8_t hours, uint8_t minutes, uint8_t seconds) {
  if (hours < 24 && minutes < 60 && seconds < 60) {
    apprtcData.time.hours = dec_to_bcd(hours);
    apprtcData.time.minutes = dec_to_bcd(minutes);
    apprtcData.time.seconds = dec_to_bcd(seconds);
  }
}

/*******************************************************************************
  Function:
    void APPRTC_SetDate(uint8_t day, uint8_t month, uint8_t year)
*/
void APPRTC_SetDate(uint8_t day, uint8_t month, uint8_t year) {
  // Validate input
  if (month < 1 || month > 12 || year > 99) {
    return;
  }
  
  uint8_t max_days = days_in_month(month, year);
  if (day < 1 || day > max_days) {
    return;
  }
  
  apprtcData.date.day = dec_to_bcd(day);
  apprtcData.date.month = dec_to_bcd(month);
  apprtcData.date.year = dec_to_bcd(year);
  
  // Recalculate weekday
  apprtcData.date.weekday = calculate_weekday(day, month, year);
}

/*******************************************************************************
  Function:
    void APPRTC_GetTime(RTC_TIME* time)
*/
void APPRTC_GetTime(RTC_TIME *time) {
  if (time != NULL) {
    time->seconds = apprtcData.time.seconds;
    time->minutes = apprtcData.time.minutes;
    time->hours = apprtcData.time.hours;
  }
}

/*******************************************************************************
  Function:
    void APPRTC_GetDate(RTC_DATE* date)
*/
void APPRTC_GetDate(RTC_DATE *date) {
  if (date != NULL) {
    date->day = apprtcData.date.day;
    date->month = apprtcData.date.month;
    date->year = apprtcData.date.year;
    date->weekday = apprtcData.date.weekday;
  }
}

/*******************************************************************************
  Function:
    void APPRTC_FormatTimeString(char* buffer, size_t buffer_size)
*/
void APPRTC_FormatTimeString(char *buffer, size_t buffer_size) {
  if (buffer != NULL && buffer_size >= 9) // "HH:MM:SS\0"
  {
    uint8_t hours = bcd_to_dec(apprtcData.time.hours);
    uint8_t minutes = bcd_to_dec(apprtcData.time.minutes);
    uint8_t seconds = bcd_to_dec(apprtcData.time.seconds);

    snprintf(buffer, buffer_size, "%02d:%02d:%02d", hours, minutes, seconds);
  }
}

/*******************************************************************************
  Function:
    void APPRTC_FormatDateString(char* buffer, size_t buffer_size)
*/
void APPRTC_FormatDateString(char *buffer, size_t buffer_size) {
  if (buffer != NULL && buffer_size >= 9) // "DD-MM-YY\0"
  {
    uint8_t day = bcd_to_dec(apprtcData.date.day);
    uint8_t month = bcd_to_dec(apprtcData.date.month);
    uint8_t year = bcd_to_dec(apprtcData.date.year);

    snprintf(buffer, buffer_size, "%02d-%02d-%02d", day, month, year);
  }
}

/*******************************************************************************
  Function:
    const char* APPRTC_GetWeekdayString(void)
    
  Summary:
    Returns the weekday as a string
*/
const char* APPRTC_GetWeekdayString(void) {
  static const char* weekdays[] = {
    "Sunday", "Monday", "Tuesday", "Wednesday", 
    "Thursday", "Friday", "Saturday"
  };
  
  if (apprtcData.date.weekday < 7) {
    return weekdays[apprtcData.date.weekday];
  }
  return "Unknown";
}

/*******************************************************************************
 End of File
 */