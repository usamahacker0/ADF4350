#include <SPI.h>
#include <ADF4350.h>

#define PLL_LE_PIN 15  // NodeMCU D8
#define MUXOUT_PIN 4  // D2 - optional for lock detect

ADF4350 PLL(PLL_LE_PIN);

void setup() {
  Serial.begin(115200);

  pinMode(MUXOUT_PIN, INPUT);

  // Initialize ADF4350 with default 1000 MHz, 10 MHz reference
  PLL.initialize(1000000, 10); // frequency in KHz, reference in MHz

  Serial.println("ADF4350 initialized!");
  Serial.println("Serial Commands:");
  Serial.println("FREQ <MHz>      -> set frequency");
  Serial.println("POWER <dBm>     -> set RF output power (-4/-1/3/5)");
  Serial.println("CE ON/OFF       -> enable/disable RF output");
  Serial.println("AUX ON/OFF      -> enable/disable AUX output");
  Serial.println("AUXPOWER <dBm>  -> set AUX power (-4/-1/3/5)");
  Serial.println("PD ON/OFF       -> power down/up VCO");
  Serial.println("LOCK            -> read PLL lock status");
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();

    if (cmd.startsWith("FREQ")) {
      long freq = cmd.substring(5).toInt();
      if (freq < 230 || freq > 4000) {
        Serial.println("Frequency out of range! 230-4000 MHz.");
      } else {
        PLL.setFreq(freq * 1000); // library uses KHz
        Serial.print("Frequency set to ");
        Serial.print(freq);
        Serial.println(" MHz");
      }
    }
    else if (cmd.startsWith("POWER")) {
      int p = cmd.substring(6).toInt();
      int pow;
      if      (p == -4) pow = 0;
      else if (p == -1) pow = 1;
      else if (p == 3)  pow = 2;
      else if (p == 5)  pow = 3;
      else {
        Serial.println("Invalid RF power! Use -4, -1, 3, 5");
        return;
      }
      PLL.setRfPower(pow);
      Serial.print("RF power set to ");
      Serial.print(p);
      Serial.println(" dBm");
    }
    else if (cmd.startsWith("CE")) {
      String val = cmd.substring(3);
      val.trim();
      if (val.equalsIgnoreCase("ON")) {
        PLL.rfEnable(true);
        Serial.println("RF output enabled");
      } else if (val.equalsIgnoreCase("OFF")) {
        PLL.rfEnable(false);
        Serial.println("RF output disabled");
      } else {
        Serial.println("Invalid CE command! Use ON or OFF");
      }
    }
    else if (cmd.startsWith("AUX")) {
      if (cmd.startsWith("AUXPOWER")) {
        int p = cmd.substring(9).toInt();
        int pow;
        if      (p == -4) pow = 0;
        else if (p == -1) pow = 1;
        else if (p == 3)  pow = 2;
        else if (p == 5)  pow = 3;
        else {
          Serial.println("Invalid AUX power! Use -4,-1,3,5");
          return;
        }
        PLL.setAuxPower(pow);
        Serial.print("AUX power set to ");
        Serial.print(p);
        Serial.println(" dBm");
      } else {
        String val = cmd.substring(4);
        val.trim();
        if (val.equalsIgnoreCase("ON")) {
          PLL.auxEnable(true);
          Serial.println("AUX output enabled");
        } else if (val.equalsIgnoreCase("OFF")) {
          PLL.auxEnable(false);
          Serial.println("AUX output disabled");
        } else {
          Serial.println("Invalid AUX command! Use ON or OFF");
        }
      }
    }
    else if (cmd.startsWith("PD")) {
      String val = cmd.substring(3);
      val.trim();
      if (val.equalsIgnoreCase("ON")) {
        PLL.powerDown(true);
        Serial.println("VCO powered down");
      } else if (val.equalsIgnoreCase("OFF")) {
        PLL.powerDown(false);
        Serial.println("VCO powered up");
      } else {
        Serial.println("Invalid PD command! Use ON or OFF");
      }
    }
    else if (cmd.equalsIgnoreCase("LOCK")) {
      Serial.print("PLL Lock Status: ");
      Serial.println(digitalRead(MUXOUT_PIN) ? "LOCKED" : "UNLOCKED");
    }
    else {
      Serial.println("Unknown command");
    }
  }
}
