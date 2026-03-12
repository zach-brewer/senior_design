#include <Arduino_AdvancedAnalog.h>

#define SAMPLE_RATE 1000000
#define BUFFER_SIZE 128
#define QUEUE_DEPTH 256
#define THRESHOLD 29500

AdvancedADC adc1(A0);
AdvancedADC adc2(A1);


uint64_t total_samples = 0;
bool running = false;

void setup() {
    Serial.begin(115200);

    if (!adc.begin(AN_RESOLUTION_16, SAMPLE_RATE, BUFFER_SIZE, QUEUE_DEPTH)) {
        Serial.println("ADC start failed!");
        while (1);
    }

}

void loop() {

    if (Serial.available()) {
        char c = Serial.read();
        if (c == 'q'){ running = false;
            Serial.println("sampling stopped");
            //adc.stop();
        }
        if (c == 'r'){ running = true;
            Serial.println("sampling started");
            total_samples = 0;
            //adc.start(SAMPLE_RATE);
        }
    }


    if (running) {
        
        SampleBuffer buf = adc.read();

        for (int i = 0; i < buf.size(); i++) {

            uint16_t sample = buf[i];

            if (sample > THRESHOLD) {

                uint64_t event_sample = total_samples + i;

                double event_time_us = event_sample * (1e6 / SAMPLE_RATE);

                Serial.print("Threshold crossed at sample: ");
                Serial.println(event_sample);

                Serial.print("Time (us): ");
                Serial.println(event_time_us, 5);
                double event_time_s = event_time_us/(1e6);
                Serial.print("Time (s): ");
                Serial.println(event_time_s, 5);

                running = false;
                break;
            }
        }

        total_samples += buf.size();
        buf.release();

    }

}