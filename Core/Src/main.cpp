#include "main.h"
#include "can.h"

#include "NMEA2000.h"
#include "NMEA2000_STM32.hpp"
#include "N2kMessages.h"
#include "N2kTimer.h"

extern "C" CAN_HandleTypeDef hcan;

void SystemClock_Config(void);
void NMEA2000_Init(tNMEA2000_STM32 *N2k);
void OnN2kOpen();
void GetWindData(float *speed_ms, float *dir_deg);
void NMEA2000_SendWindData(tNMEA2000_STM32 *N2k);

// ====== Timing configuration ======
#define WIND_UPDATE_PERIOD  100  // ms (10 Hz) - matches official WindMonitor.ino
#define WIND_OFFSET         500  // ms (offset from other messages)

// ====== Message Scheduler ======
// Define scheduler for wind messages. Disabled at start, will be enabled in OnN2kOpen
tN2kSyncScheduler WindScheduler(false, WIND_UPDATE_PERIOD, WIND_OFFSET);

int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_CAN_Init();

  tNMEA2000_STM32 N2k(&hcan);
  NMEA2000_Init(&N2k);

  while (1)
  {
    NMEA2000_SendWindData(&N2k);
    N2k.ParseMessages();
  }
}

// =====================
// NMEA2000 Init
// =====================
void NMEA2000_Init(tNMEA2000_STM32 *N2k)
{
  // Set Product information - matches official WindMonitor.ino pattern
  N2k->SetProductInformation("00000007",                  // Manufacturer's Model serial code
                             100,                         // Manufacturer's product code
                             "N2K fake wind data",       // Manufacturer's Model ID
                             "1.0.0.24 (2026-01-12)",     // Manufacturer's Software version code
                             "1.0.0.0 (2026-01-12)"       // Manufacturer's Model version
                             );
  // Set device information - matches official WindMonitor.ino
  N2k->SetDeviceInformation(1,    // Unique number. Use e.g. Serial number.
                            130,  // Device function=Atmospheric. See codes on https://web.archive.org/web/20190531120557/https://www.nmea.org/Assets/20120726%20nmea%202000%20class%20&%20function%20codes%20v%202.00.pdf
                            85,   // Device class=External Environment. See codes on https://web.archive.org/web/20190531120557/https://www.nmea.org/Assets/20120726%20nmea%202000%20class%20&%20function%20codes%20v%202.00.pdf
                            2046  // Just choosen free from code list on https://web.archive.org/web/20190529161431/http://www.nmea.org/Assets/20121020%20nmea%202000%20registration%20list.pdf
                            );
  // If you also want to see all traffic on the bus use N2km_ListenAndNode instead of N2km_NodeOnly below
  N2k->SetMode(tNMEA2000::N2km_NodeOnly,23);
  N2k->EnableForward(false);
  // Here we tell library, which PGNs we transmit
  static const unsigned long TransmitMessages[] PROGMEM={130306L,0};
  N2k->ExtendTransmitMessages(TransmitMessages);
  // Define OnOpen call back. This will be called, when CAN is open and system starts address claiming.
  N2k->SetOnOpen(OnN2kOpen);
  N2k->Open();
}

// =====================
// OnN2kOpen Callback
// =====================
void OnN2kOpen()
{
  // Start scheduler when N2K bus communication begins
  WindScheduler.UpdateNextTime();
}

// =====================
// Get Wind Data
// =====================
void GetWindData(float *speed_ms, float *dir_deg)
{
  // Fixed demo values - replace with actual sensor readings
  *speed_ms = 7.2f;  // m/s
  *dir_deg = 35.0f;  // degrees
}

void NMEA2000_SendWindData(tNMEA2000_STM32 *N2k)
{
  tN2kMsg N2kMsg;

  if ( WindScheduler.IsTime() ) {
    WindScheduler.UpdateNextTime();
    
    // Get current wind data
    float WindSpeed, WindAngle;
    GetWindData(&WindSpeed, &WindAngle);
    
    SetN2kWindSpeed(N2kMsg, 1, WindSpeed, DegToRad(WindAngle), N2kWind_Apprent);
    N2k->SendMsg(N2kMsg);
  }
}

void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

extern "C" void Error_Handler(void)
{
  __disable_irq();
  while (1)
  {
  }
}

#ifdef USE_FULL_ASSERT
extern "C" void assert_failed(uint8_t *file, uint32_t line)
{
  (void)file;
  (void)line;
}
#endif
