#include <unity.h>
#include "ParkingSystem.h"
#include <string>

class GateSpy : public Gate {
public:
    int opens = 0;
    void open() override { opens++; }
};
class FakeClock : public Clock {
public:
    unsigned long time = 0;
    unsigned long now() override { return time; }
};

void test_entry() {
    GateSpy gate; FakeClock clock;
    ParkingSystem parking(gate, clock);
    TEST_ASSERT_TRUE(parking.enter("BE123"));
    TEST_ASSERT_EQUAL_INT(1, parking.count());
    TEST_ASSERT_EQUAL_INT(1, gate.opens);
}
void test_invalid_and_duplicate() {
    GateSpy gate; FakeClock clock;
    ParkingSystem parking(gate, clock);
    TEST_ASSERT_FALSE(parking.enter(""));
    TEST_ASSERT_TRUE(parking.enter("BE123"));
    TEST_ASSERT_FALSE(parking.enter("BE123"));
    TEST_ASSERT_EQUAL_INT(1, gate.opens);
}
void test_price_and_payment() {
    GateSpy gate; FakeClock clock;
    ParkingSystem parking(gate, clock);
    parking.enter("BE123");
    clock.time = 7200000UL;
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 4.0f, parking.price("BE123"));
    TEST_ASSERT_FALSE(parking.pay("BE123", 3.0f));
    TEST_ASSERT_TRUE(parking.pay("BE123", 4.0f));
    TEST_ASSERT_TRUE(parking.isPaid("BE123"));
    TEST_ASSERT_FALSE(parking.pay("BE123", 4.0f));
}
void test_exit() {
    GateSpy gate; FakeClock clock;
    ParkingSystem parking(gate, clock);
    parking.enter("BE123");
    TEST_ASSERT_FALSE(parking.leave("BE123"));
    TEST_ASSERT_EQUAL_INT(1, gate.opens);
    parking.pay("BE123", 0);
    TEST_ASSERT_TRUE(parking.leave("BE123"));
    TEST_ASSERT_EQUAL_INT(2, gate.opens);
    TEST_ASSERT_EQUAL_INT(0, parking.count());
}
void test_unknown_car() {
    GateSpy gate; FakeClock clock;
    ParkingSystem parking(gate, clock);
    TEST_ASSERT_FALSE(parking.pay("XX", 10));
    TEST_ASSERT_FALSE(parking.leave("XX"));
    TEST_ASSERT_EQUAL_INT(0, gate.opens);
}
void test_full() {
    GateSpy gate; FakeClock clock;
    ParkingSystem parking(gate, clock);
    for (int i = 0; i < 20; i++)
        TEST_ASSERT_TRUE(parking.enter("CAR" + std::to_string(i)));
    TEST_ASSERT_FALSE(parking.enter("EXTRA"));
    TEST_ASSERT_EQUAL_INT(20, gate.opens);
}
int main() {
    UNITY_BEGIN();
    RUN_TEST(test_entry);
    RUN_TEST(test_invalid_and_duplicate);
    RUN_TEST(test_price_and_payment);
    RUN_TEST(test_exit);
    RUN_TEST(test_unknown_car);
    RUN_TEST(test_full);
    return UNITY_END();
}
