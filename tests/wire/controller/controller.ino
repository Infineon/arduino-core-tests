#include "ottu.hpp"
#include <Wire.h>

const static uint8_t slaveAddress = 8U;
const static uint8_t slaveIncrement = 10U;
const static uint8_t masterIncrement = 1U;

const static uint8_t globalQuantityMax = 20U;

static uint8_t globalQuantity = 8U;

static uint8_t masterData[globalQuantityMax] = {0};

static TwoWire *master = nullptr;

static bool masterSend(const uint8_t *data, const uint8_t quantity) {
    master->beginTransmission(slaveAddress);

    TEST_ASSERT_EQUAL_UINT8(quantity, master->write(data, quantity));
    TEST_ASSERT_EQUAL_UINT8(0U, master->endTransmission()); // TODO: Fails from time to time !

    return true;
}

static bool masterReceive(uint8_t *data, uint8_t &quantity) {
    uint8_t count = 0;
    uint8_t locQuantity = quantity;

    TEST_ASSERT_EQUAL_UINT8(quantity, master->requestFrom(slaveAddress, quantity));
    TEST_ASSERT_EQUAL_UINT8(quantity, master->available());

    while (master->available() > 0) {
        uint8_t peekValue = master->peek();
        data[count] = master->read();

        TEST_ASSERT_EQUAL_UINT8(peekValue, data[count]);

        ++count;
    }

    TEST_ASSERT_EQUAL_UINT8(quantity, count);

    quantity = count;

    return quantity == locQuantity;
}

static void IIC_pingPong(uint8_t quantity, uint8_t iterations) {
    globalQuantity = quantity;

    uint8_t masterDataCopy[quantity];

    for (uint8_t loop = 0; loop < iterations; ++loop) {
        TEST_ASSERT_TRUE(masterSend(masterData, quantity));

        #ifdef TRACE_OUTPUT

        printArray("\nMaster send", masterData, quantity);

        #endif

        for (uint8_t i = 0; i < quantity; ++i) {
            masterDataCopy[i] = masterData[i] + slaveIncrement;
        }

        TEST_ASSERT_TRUE(masterReceive(masterData, quantity));

        #ifdef TRACE_OUTPUT

        printArray("\nMaster received", masterData, quantity);

        #endif

        TEST_ASSERT_EQUAL_UINT8_ARRAY(masterDataCopy, masterData, quantity);

        for (uint8_t i = 0; i < quantity; ++i) {
            masterData[i] += masterIncrement;
        }
    }
}

OTTUNITY_TEST_SETUP() {
    for (uint8_t count = 0; count < globalQuantity; ++count) {
        masterData[count] = 0;
    }
}

OTTUNITY_TEST(controller_begin) {
    master = &Wire;

    master->begin();

    // Wait for the peripheral to come up.
    for (uint32_t t0 = millis(); millis() - t0 < 10000; delay(10)) {
        master->beginTransmission(slaveAddress);
        if (master->endTransmission() == 0) {
            break;
        }
    }
}

OTTUNITY_TEST(check_ping_pong) {
    // TODO: Loop over different amounts of data, clock frequencies and other parameters !
    // Must set variable globalQuantity identically in slave and master ! This can be done by
    // communicating that value from master to slave, thereby allowing for a more dynamic behaviour.
    // IIC_pingPong(1, 15);
    // IIC_pingPong(2, 15);
    IIC_pingPong(8, 15);
}

OTTUNITY_TEST(controller_end) {
    master->end();
}

OTTUNITY_RUN();