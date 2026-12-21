#include "ottu.hpp"
#include <Wire.h>

const static uint8_t slaveAddress = 8U;
const static uint8_t slaveIncrement = 10U;

const static uint8_t globalQuantityMax = 20U;

static uint8_t globalQuantity = 8U;

volatile static uint8_t slaveData[globalQuantityMax] = {0};

volatile static uint8_t howManyCopy[globalQuantityMax] = {0};
volatile static uint8_t availCopy[globalQuantityMax] = {0};
volatile static uint8_t peekCopy[globalQuantityMax] = {0};

volatile static uint8_t bytesWrittenCopy = 0;

static TwoWire *slave = nullptr;

static void slaveReceiveEventIIC(int howMany) {
    uint8_t count = 0;

    while (slave->available() > 0) {
        howManyCopy[count] = howMany;
        availCopy[count] = slave->available();
        peekCopy[count] = slave->peek();
        slaveData[count] = slave->read();
        ++count;
    }
}

static void slaveRequestEventIIC() {
    uint8_t count = 0;

    while (count < globalQuantity) {
        slaveData[count] += slaveIncrement;
        ++count;
    }

    bytesWrittenCopy = slave->write((const uint8_t *)slaveData, globalQuantity);
}

// Method invoked before a test suite is run.
OTTUNITY_TEST(peripheral_begin) {
    slave = &Wire;

    slave->begin(slaveAddress);
    slave->onReceive(slaveReceiveEventIIC);
    slave->onRequest(slaveRequestEventIIC);
}


OTTUNITY_TEST(check_ping_pong)  {
    // Wait for the controller.
    for (uint32_t t0 = millis(); bytesWrittenCopy == 0 && millis() - t0 < 10000;) { delay(1); }
    delay(200);

    #ifdef TRACE_OUTPUT

    printArray("\nslaveData", slaveData, globalQuantity);
    printArray("howManyCopy", howManyCopy, globalQuantity);
    printArray("availCopy", availCopy, globalQuantity);
    printArray("peekCopy", peekCopy, globalQuantity);
    Serial.flush();

    Serial.print("bytesWrittenCopy : ");
    Serial.println(bytesWrittenCopy);
    Serial.flush();

    #endif

    for (uint8_t i = 0; i < globalQuantity; ++i) {
        TEST_ASSERT_EQUAL_UINT8(globalQuantity, howManyCopy[i]);
        TEST_ASSERT_EQUAL_UINT8(availCopy[i], globalQuantity - i);

        peekCopy[i] += slaveIncrement;
    }

    TEST_ASSERT_EQUAL_UINT8_ARRAY(slaveData, peekCopy, globalQuantity);

    TEST_ASSERT_EQUAL_UINT8(globalQuantity, bytesWrittenCopy);
}

OTTUNITY_TEST(peripheral_end) {
    // slave->end(); // TODO: Why can end() not be called here without disrupting the execution ?
}


OTTUNITY_RUN();