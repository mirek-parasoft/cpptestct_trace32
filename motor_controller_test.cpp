#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <climits>
#include "motor_controller.h"
#include "comm-plugin/cpptest_gtest_xml_listener.h"

// Validate the target assumption behind the processCommand coverage suppressions.
static_assert(LONG_MIN == INT_MIN && LONG_MAX == INT_MAX,
              "Revisit processCommand range-check coverage on wider-long targets");

int main(int argc, char** const argv) {
  ::testing::InitGoogleTest(&argc, argv);
  
  cpptest::InstallXmlTransportListener();

  const int test_result = RUN_ALL_TESTS();
  const int transport_result =
      cpptest::GetXmlTransportStatus();
  
  return (test_result == 0 && transport_result == 0)
             ? 0
             : 1;
} 

// 
TEST(BasicTests, TestValueAboveMaxTreshold) {
  RecordProperty("cpptest_filename", __FILE__);
  RecordProperty("req", "REQ-123-ZERO");
 
  EXPECT_EQ(computeControl(600, 10), 60);
}

// 
TEST(BasicTests, TestGetValueBelowMaxTreshold) {
  RecordProperty("cpptest_filename", __FILE__);
  RecordProperty("req", "REQ-123-POSITIVE");

  EXPECT_EQ(computeControl(200, 10), 600);
}

TEST(BasicTests, ComputeControlUsesDefaultForZeroDivisor) {
  RecordProperty("cpptest_filename", __FILE__);

  EXPECT_EQ(computeControl(600, 0), DEFAULT_VALUE);
}

TEST(BasicTests, SetMotorSpeedZero) {
  RecordProperty("cpptest_filename", __FILE__);
  RecordProperty("req", "REQ-123-POSITIVE");

  EXPECT_EQ(processCommand("SET", "0"), 0);
}

TEST(BasicTests, SetMotorSpeedRejectsInvalidNumbers) {
  RecordProperty("cpptest_filename", __FILE__);

  const uint16_t previousSpeed = MOTOR_SPEED;
  MOTOR_SPEED = 123;
  EXPECT_EQ(processCommand("SET", ""), -1);
  EXPECT_EQ(processCommand("SET", "invalid"), -1);
  EXPECT_EQ(processCommand("SET", "12x"), -1);
  EXPECT_EQ(processCommand("SET", "999999999999999999999999"), -1);
  EXPECT_EQ(MOTOR_SPEED, 123);
  MOTOR_SPEED = previousSpeed;
}

TEST(BasicTests, canStartMotor) {
  RecordProperty("cpptest_filename", __FILE__);
  RecordProperty("req", "REQ-123-POSITIVE");

  EXPECT_TRUE(canStartMotor(true, true, false));
  EXPECT_FALSE(canStartMotor(false, true, false));
}

TEST(BasicTests, StartRequestedWithOpenGuardIsRejected) {
  RecordProperty("cpptest_filename", __FILE__);

  EXPECT_FALSE(canStartMotor(true, false, false));
}

TEST(BasicTests, StartRequestedWithActiveFaultIsRejected) {
  RecordProperty("cpptest_filename", __FILE__);

  EXPECT_FALSE(canStartMotor(true, true, true));
}

TEST(BasicTests, ProcessorReadAddsSensorValueAndControl) {
  RecordProperty("cpptest_filename", __FILE__);

  const uint16_t previousSensor = SENSOR_DATA;
  SENSOR_DATA = 200;
  const int result = processor("READ", "");
  SENSOR_DATA = previousSensor;

  EXPECT_EQ(result, 800);
}

TEST(BasicTests, ProcessorUnknownCommandUsesDefaultControl) {
  RecordProperty("cpptest_filename", __FILE__);

  const uint16_t previousSensor = SENSOR_DATA;
  SENSOR_DATA = 50;
  const int result = processor("UNKNOWN", "");
  SENSOR_DATA = previousSensor;

  EXPECT_EQ(result, 9);
}

TEST(BasicTests, ComputeStartupSpeedUsesPresetOnlyWhenEnabled) {
  RecordProperty("cpptest_filename", __FILE__);

  EXPECT_EQ(computeStartupSpeed(true, 250), 250);
  EXPECT_EQ(computeStartupSpeed(false, 250), 0);
}
