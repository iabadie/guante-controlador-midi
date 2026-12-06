#include <BLEMidi.h>
#include <unity.h>
#include "Arduino.h"
#include "fakes.hpp"
#include "Modules/Utils/Ports.hpp"
#include "Modules/Capture/TouchSensorCapture.hpp"
#include "Modules/Capture/HallSensorCapture.hpp"
#include "Modules/Selectors/ScaleSelector.hpp"
#include "Modules/Selectors/SustainSelector.hpp"
#include "Modules/Selectors/SetupGestureSelector.hpp"
#include "Modules/Selectors/GyroNoteSelector.hpp"
#include "Modules/Selectors/ExpressionSelector.hpp"
#include "Modules/Selectors/ScaleNoteSelector.hpp"
#include "Modules/BleMidi/BleMidi.hpp"

void setUp(void) {
  fakearduino::resetAll();
}

void tearDown(void) {}

// ---------------------------------------------------------------------
// TouchSensorCapture
// ---------------------------------------------------------------------

void test_touch_constructor_valid_port_sets_selected_port(void) {
  TouchSensorCapture sensor(I1_PORT, 7);
  TEST_ASSERT_EQUAL_INT(I1_PORT, sensor.selectedPort);
  TEST_ASSERT_EQUAL_INT(7, sensor.id);
}

void test_touch_constructor_invalid_port_leaves_selected_port_unset(void) {
  TouchSensorCapture sensor(99, 1);
  TEST_ASSERT_EQUAL_INT(-1, sensor.selectedPort);
}

void test_touch_get_sensor_value_low_returns_zero(void) {
  TouchSensorCapture sensor(I2_PORT, 1);
  fakearduino::setPin(I2_PORT, 0);
  TEST_ASSERT_EQUAL_INT(0, sensor.GetSensorValue());
}

void test_touch_get_sensor_value_high_normalizes_to_one(void) {
  TouchSensorCapture sensor(I2_PORT, 1);
  fakearduino::setPin(I2_PORT, 5); // any nonzero reading should normalize to 1
  TEST_ASSERT_EQUAL_INT(1, sensor.GetSensorValue());
}

// ---------------------------------------------------------------------
// HallSensorCapture
// ---------------------------------------------------------------------

void test_hall_constructor_valid_port_sets_selected_port(void) {
  HallSensorCapture sensor(I3_PORT, 2);
  TEST_ASSERT_EQUAL_INT(I3_PORT, sensor.selectedPort);
}

void test_hall_constructor_invalid_port_leaves_selected_port_unset(void) {
  HallSensorCapture sensor(5, 2);
  TEST_ASSERT_EQUAL_INT(-1, sensor.selectedPort);
}

void test_hall_get_sensor_value_invalid_port_returns_zero(void) {
  HallSensorCapture sensor(5, 2); // invalid port, never configured
  TEST_ASSERT_EQUAL_INT(0, sensor.GetSensorValue());
}

void test_hall_get_sensor_value_applies_exponential_filter(void) {
  HallSensorCapture sensor(I1_PORT, 1);
  fakearduino::setPin(I1_PORT, 1000);
  TEST_ASSERT_EQUAL_INT(200, sensor.GetSensorValue()); // 0*0.8 + 1000*0.2
  TEST_ASSERT_EQUAL_INT(360, sensor.GetSensorValue()); // 200*0.8 + 1000*0.2
}

// ---------------------------------------------------------------------
// ScaleSelector
// ---------------------------------------------------------------------

void test_scale_selector_returns_negative_one_when_no_finger_active(void) {
  FakeSensorCapture s1, s2, s3;
  ScaleSelector selector(&s1, &s2, &s3);
  TEST_ASSERT_EQUAL_INT(-1, selector.GetCurrentScale());
}

void test_scale_selector_finger1_selects_scale_zero(void) {
  FakeSensorCapture s1, s2, s3;
  s1.value = 1;
  ScaleSelector selector(&s1, &s2, &s3);
  TEST_ASSERT_EQUAL_INT(0, selector.GetCurrentScale());
}

void test_scale_selector_finger2_selects_scale_one(void) {
  FakeSensorCapture s1, s2, s3;
  s2.value = 1;
  ScaleSelector selector(&s1, &s2, &s3);
  TEST_ASSERT_EQUAL_INT(1, selector.GetCurrentScale());
}

void test_scale_selector_finger3_selects_scale_two(void) {
  FakeSensorCapture s1, s2, s3;
  s3.value = 1;
  ScaleSelector selector(&s1, &s2, &s3);
  TEST_ASSERT_EQUAL_INT(2, selector.GetCurrentScale());
}

void test_scale_selector_finger3_has_priority_over_finger1(void) {
  FakeSensorCapture s1, s2, s3;
  s1.value = 1;
  s3.value = 1;
  ScaleSelector selector(&s1, &s2, &s3);
  TEST_ASSERT_EQUAL_INT(2, selector.GetCurrentScale());
}

// ---------------------------------------------------------------------
// SustainSelector
// ---------------------------------------------------------------------

void test_sustain_selector_inactive_with_zero_fingers(void) {
  FakeSensorCapture s1, s2, s3;
  SustainSelector selector(&s1, &s2, &s3);
  TEST_ASSERT_FALSE(selector.IsSustainActive());
}

void test_sustain_selector_inactive_with_one_finger(void) {
  FakeSensorCapture s1, s2, s3;
  s1.value = 1;
  SustainSelector selector(&s1, &s2, &s3);
  TEST_ASSERT_FALSE(selector.IsSustainActive());
}

void test_sustain_selector_active_with_two_fingers(void) {
  FakeSensorCapture s1, s2, s3;
  s1.value = 1;
  s2.value = 1;
  SustainSelector selector(&s1, &s2, &s3);
  TEST_ASSERT_TRUE(selector.IsSustainActive());
}

void test_sustain_selector_active_with_three_fingers(void) {
  FakeSensorCapture s1, s2, s3;
  s1.value = 1;
  s2.value = 1;
  s3.value = 1;
  SustainSelector selector(&s1, &s2, &s3);
  TEST_ASSERT_TRUE(selector.IsSustainActive());
}

// ---------------------------------------------------------------------
// SetupGestureSelector
// ---------------------------------------------------------------------

void test_setup_gesture_inactive_when_not_all_fingers_active(void) {
  FakeSensorCapture s1, s2, s3;
  s1.value = 1;
  s2.value = 1;
  SetupGestureSelector selector(&s1, &s2, &s3);
  TEST_ASSERT_FALSE(selector.IsActive());
}

void test_setup_gesture_active_when_all_fingers_active(void) {
  FakeSensorCapture s1, s2, s3;
  s1.value = 1;
  s2.value = 1;
  s3.value = 1;
  SetupGestureSelector selector(&s1, &s2, &s3);
  TEST_ASSERT_TRUE(selector.IsActive());
}

// ---------------------------------------------------------------------
// GyroNoteSelector
// ---------------------------------------------------------------------

void test_gyro_note_selector_within_throttle_window_ignores_sensor(void) {
  FakeMotionCapture motion;
  motion.angleX = 999; // would clamp to 4 if it were actually read
  GyroNoteSelector selector(motion);
  fakearduino::setMillis(0);
  TEST_ASSERT_EQUAL_INT(-1, selector.GetNote());
}

void test_gyro_note_selector_requires_two_ticks_before_accepting_new_note(void) {
  FakeMotionCapture motion;
  motion.angleX = 61;
  GyroNoteSelector selector(motion);

  fakearduino::setMillis(20);
  TEST_ASSERT_EQUAL_INT(-1, selector.GetNote()); // first real read, held back one tick

  fakearduino::setMillis(40);
  TEST_ASSERT_EQUAL_INT(1, selector.GetNote()); // confirmed on the second read

  fakearduino::setMillis(60);
  TEST_ASSERT_EQUAL_INT(1, selector.GetNote()); // stable
}

void test_gyro_note_selector_clamps_out_of_range_angle(void) {
  FakeMotionCapture motion;
  motion.angleX = 999;
  GyroNoteSelector selector(motion);

  fakearduino::setMillis(20);
  TEST_ASSERT_EQUAL_INT(-1, selector.GetNote());

  fakearduino::setMillis(40);
  TEST_ASSERT_EQUAL_INT(4, selector.GetNote());
}

void test_gyro_note_selector_custom_range_changes_mapping(void) {
  FakeMotionCapture motion;
  motion.angleX = 4;
  GyroNoteSelector selector(motion);
  selector.SetRange(0, 4); // narrow range instead of the 0-120 default

  fakearduino::setMillis(20);
  TEST_ASSERT_EQUAL_INT(-1, selector.GetNote());

  fakearduino::setMillis(40);
  TEST_ASSERT_EQUAL_INT(3, selector.GetNote()); // would be 0 with the default range
}

// ---------------------------------------------------------------------
// ExpressionSelector
// ---------------------------------------------------------------------

void test_expression_selector_first_significant_reading_is_accepted(void) {
  FakeMotionCapture motion;
  motion.angleY = 20;
  ExpressionSelector selector(motion);
  TEST_ASSERT_EQUAL_INT(58, selector.GetExpression());
}

void test_expression_selector_stable_reading_stays_the_same(void) {
  FakeMotionCapture motion;
  motion.angleY = 20;
  ExpressionSelector selector(motion);
  int first = selector.GetExpression();
  int second = selector.GetExpression();
  TEST_ASSERT_EQUAL_INT(first, second);
}

// Regression test for a fixed bug: lastExpression used to start at -1,
// only 1 away from a computed expression of 0 - inside the "< 2 = ignore"
// quiet zone - so the selector got permanently stuck returning -1 whenever
// the very first reading mapped to 0. lastExpression now starts far outside
// the valid range, so the first reading is always accepted.
void test_expression_selector_first_reading_of_zero_is_accepted(void) {
  FakeMotionCapture motion;
  motion.angleY = -300;
  ExpressionSelector selector(motion);
  TEST_ASSERT_EQUAL_INT(0, selector.GetExpression());
}

void test_expression_selector_custom_range_changes_mapping(void) {
  FakeMotionCapture motion;
  motion.angleY = 100;
  ExpressionSelector selector(motion);
  selector.SetRange(0, 100); // instead of the -15..20 default
  TEST_ASSERT_EQUAL_INT(6, selector.GetExpression()); // would be 72 with the default range
}

// ---------------------------------------------------------------------
// ScaleNoteSelector
// ---------------------------------------------------------------------

static int memoryScales[15] = {
  36, 38, 40, 41, 43,
  45, 46, 48, 50, 52,
  53, 55, 57, 58, 60
};

void test_scale_note_selector_gate_closed_when_gyro_not_ready(void) {
  FakeMotionCapture motion;
  motion.angleX = 61;
  GyroNoteSelector gyro(motion);
  FakeSensorCapture s1, s2, s3;
  s1.value = 1;
  ScaleSelector scale(&s1, &s2, &s3);
  ScaleNoteSelector selector(gyro, scale);
  selector.SetScales(memoryScales);

  fakearduino::setMillis(20);
  TEST_ASSERT_EQUAL_INT(-1, selector.GetNote());
}

void test_scale_note_selector_resolves_note_when_both_ready(void) {
  FakeMotionCapture motion;
  motion.angleX = 61;
  GyroNoteSelector gyro(motion);
  FakeSensorCapture s1, s2, s3;
  s1.value = 1; // scale index 0
  ScaleSelector scale(&s1, &s2, &s3);
  ScaleNoteSelector selector(gyro, scale);
  selector.SetScales(memoryScales);

  fakearduino::setMillis(20);
  selector.GetNote(); // warm-up tick, gyro debounce still rejecting

  fakearduino::setMillis(40);
  TEST_ASSERT_EQUAL_INT(62, selector.GetNote()); // scale 0, cell 1 -> memoryScales[1]

  fakearduino::setMillis(60);
  TEST_ASSERT_EQUAL_INT(62, selector.GetNote()); // stable
}

void test_scale_note_selector_gate_closed_when_no_finger_active(void) {
  FakeMotionCapture motion;
  motion.angleX = 61;
  GyroNoteSelector gyro(motion);
  FakeSensorCapture s1, s2, s3;
  s1.value = 1;
  ScaleSelector scale(&s1, &s2, &s3);
  ScaleNoteSelector selector(gyro, scale);
  selector.SetScales(memoryScales);

  fakearduino::setMillis(20);
  selector.GetNote();
  fakearduino::setMillis(40);
  selector.GetNote(); // note is now confirmed internally

  fakearduino::setMillis(60);
  s1.value = 0; // finger released -> scale gate closes
  TEST_ASSERT_EQUAL_INT(-1, selector.GetNote());
}

void test_scale_note_selector_returns_no_note_without_scales(void) {
  FakeMotionCapture motion;
  motion.angleX = 61;
  GyroNoteSelector gyro(motion);
  FakeSensorCapture s1, s2, s3;
  s1.value = 1;
  ScaleSelector scale(&s1, &s2, &s3);
  ScaleNoteSelector selector(gyro, scale);

  fakearduino::setMillis(20);
  selector.GetNote();
  fakearduino::setMillis(40);
  TEST_ASSERT_EQUAL_INT(-1, selector.GetNote());
}

void test_scale_note_selector_returns_no_note_for_unset_memory_value(void) {
  FakeMotionCapture motion;
  motion.angleX = 61;
  GyroNoteSelector gyro(motion);
  FakeSensorCapture s1, s2, s3;
  s1.value = 1;
  ScaleSelector scale(&s1, &s2, &s3);
  ScaleNoteSelector selector(gyro, scale);
  int unsetScales[15];
  for (int i = 0; i < 15; i++) unsetScales[i] = -1;
  selector.SetScales(unsetScales);

  fakearduino::setMillis(20);
  selector.GetNote();
  fakearduino::setMillis(40);
  TEST_ASSERT_EQUAL_INT(-1, selector.GetNote());
}

static void upd(BleMidi& e, const MotionDataResult& d, unsigned long t);

static MotionDataResult midiData(int note, bool sustain = false, int expression = 0) {
  MotionDataResult d;
  d.note = note;
  d.opParameters.sendNote = note != -1;
  d.ccParameters.sustain = sustain;
  d.ccParameters.expresion = expression;
  return d;
}

static void upd(BleMidi& e, const MotionDataResult& d, unsigned long t) {
  fakearduino::setMillis(t);
  e.sendNote(d);
}

void test_blemidi_sustain_entered_while_note_playing_does_not_leak_note(void) {
  BleMidi e; BLEMidiServer.reset(); BLEMidiServer.connected = true;
  unsigned long t = 0;
  upd(e, midiData(60), t += 10);
  upd(e, midiData(60, true), t += 10);
  upd(e, midiData(62, true), t += 10);
  upd(e, midiData(-1), t += 10);
  TEST_ASSERT_EQUAL_INT(0, BLEMidiServer.soundingCount());
  TEST_ASSERT_EQUAL_INT(-1, e.getActiveNote());
}

void test_blemidi_sustain_holds_current_note_while_tilting(void) {
  BleMidi e; BLEMidiServer.reset(); BLEMidiServer.connected = true;
  unsigned long t = 0;
  upd(e, midiData(60), t += 10);
  upd(e, midiData(62, true), t += 10);
  TEST_ASSERT_EQUAL_INT(60, e.getActiveNote());
  TEST_ASSERT_EQUAL_INT(0, BLEMidiServer.count("on62"));
}

void test_blemidi_never_sends_invalid_note_number(void) {
  BleMidi e; BLEMidiServer.reset(); BLEMidiServer.connected = true;
  unsigned long t = 0;
  upd(e, midiData(60), t += 10);
  upd(e, midiData(-1), t += 10);
  upd(e, midiData(64), t += 10);
  for (auto& m : BLEMidiServer.log) TEST_ASSERT_FALSE(m.find("-1") != std::string::npos);
  TEST_ASSERT_EQUAL_INT(1, BLEMidiServer.count("off60"));
}

void test_blemidi_note_change_turns_previous_note_off(void) {
  BleMidi e; BLEMidiServer.reset(); BLEMidiServer.connected = true;
  unsigned long t = 0;
  upd(e, midiData(60), t += 10);
  upd(e, midiData(62), t += 10);
  TEST_ASSERT_EQUAL_INT(1, BLEMidiServer.count("off60"));
  TEST_ASSERT_EQUAL_INT(1, BLEMidiServer.soundingCount());
}

void test_blemidi_sustain_release_without_note_turns_note_off(void) {
  BleMidi e; BLEMidiServer.reset(); BLEMidiServer.connected = true;
  unsigned long t = 0;
  upd(e, midiData(60, true), t += 10);
  upd(e, midiData(-1), t += 10);
  TEST_ASSERT_EQUAL_INT(0, BLEMidiServer.soundingCount());
}

void test_blemidi_silence_cleanup_resends_note_off_and_all_notes_off(void) {
  BleMidi e; BLEMidiServer.reset(); BLEMidiServer.connected = true;
  unsigned long t = 0;
  upd(e, midiData(60), t += 10);
  upd(e, midiData(-1), t += 10);
  TEST_ASSERT_EQUAL_INT(1, BLEMidiServer.count("off60"));
  upd(e, midiData(-1), t += 100);
  TEST_ASSERT_EQUAL_INT(1, BLEMidiServer.count("cc123=0"));
  upd(e, midiData(-1), t += 250);
  TEST_ASSERT_EQUAL_INT(2, BLEMidiServer.count("off60"));
  TEST_ASSERT_EQUAL_INT(2, BLEMidiServer.count("cc123=0"));
  upd(e, midiData(-1), t += 500);
  TEST_ASSERT_EQUAL_INT(2, BLEMidiServer.count("cc123=0"));
}

static std::string cc11(int value) { return "cc11=" + std::to_string(value); }

void test_blemidi_expression_not_sent_while_silent(void) {
  BleMidi e; BLEMidiServer.reset(); BLEMidiServer.connected = true;
  unsigned long t = 0;
  upd(e, midiData(-1, false, 10), t += 10);
  upd(e, midiData(-1, false, 100), t += 10);
  upd(e, midiData(-1, false, 20), t += 10);
  for (auto& m : BLEMidiServer.log) TEST_ASSERT_FALSE(m.rfind("cc11=", 0) == 0);
}

void test_blemidi_expression_never_mutes_volume(void) {
  BleMidi e; BLEMidiServer.reset(); BLEMidiServer.connected = true;
  upd(e, midiData(60, false, 0), 10);
  TEST_ASSERT_EQUAL_INT(1, BLEMidiServer.count(cc11(BleMidi::EXPRESSION_CC_FLOOR)));
  TEST_ASSERT_EQUAL_INT(BleMidi::VELOCITY_FLOOR, BLEMidiServer.lastNoteOnVelocity);
}

void test_blemidi_expression_full_scale_reaches_127(void) {
  BleMidi e; BLEMidiServer.reset(); BLEMidiServer.connected = true;
  upd(e, midiData(60, false, 127), 10);
  TEST_ASSERT_EQUAL_INT(1, BLEMidiServer.count(cc11(127)));
  TEST_ASSERT_EQUAL_INT(127, BLEMidiServer.lastNoteOnVelocity);
}

void test_blemidi_expression_rate_limited_to_10ms_and_final_value_arrives(void) {
  BleMidi e; BLEMidiServer.reset(); BLEMidiServer.connected = true;
  upd(e, midiData(60, false, 0), 0);
  upd(e, midiData(60, false, 60), 4);
  upd(e, midiData(60, false, 100), 8);
  TEST_ASSERT_EQUAL_INT(0, BLEMidiServer.count(cc11(32 + (100 * 95) / 127)));
  upd(e, midiData(60, false, 100), 10);
  TEST_ASSERT_EQUAL_INT(1, BLEMidiServer.count(cc11(32 + (100 * 95) / 127)));
  TEST_ASSERT_EQUAL_INT(0, BLEMidiServer.count(cc11(32 + (60 * 95) / 127)));
}

void test_blemidi_expression_ignores_changes_below_min_step(void) {
  BleMidi e; BLEMidiServer.reset(); BLEMidiServer.connected = true;
  upd(e, midiData(60, false, 64), 0);
  int sentBefore = 0;
  for (auto& m : BLEMidiServer.log) if (m.rfind("cc11=", 0) == 0) sentBefore++;
  upd(e, midiData(60, false, 65), 20);
  upd(e, midiData(60, false, 66), 40);
  int sentAfter = 0;
  for (auto& m : BLEMidiServer.log) if (m.rfind("cc11=", 0) == 0) sentAfter++;
  TEST_ASSERT_EQUAL_INT(sentBefore, sentAfter);
}

void test_blemidi_note_attack_carries_current_expression_immediately(void) {
  BleMidi e; BLEMidiServer.reset(); BLEMidiServer.connected = true;
  upd(e, midiData(60, false, 90), 6);
  std::string expected = cc11(32 + (90 * 95) / 127);
  TEST_ASSERT_EQUAL_INT(1, BLEMidiServer.count(expected));
  size_t cc = 0, on = 0;
  for (size_t i = 0; i < BLEMidiServer.log.size(); i++) {
    if (BLEMidiServer.log[i] == expected) cc = i;
    if (BLEMidiServer.log[i] == "on60") on = i;
  }
  TEST_ASSERT_TRUE(cc < on);
}

void test_blemidi_connection_loss_resets_state_and_reconnect_cleans_receiver(void) {
  BleMidi e; BLEMidiServer.reset(); BLEMidiServer.connected = true;
  upd(e, midiData(60), 10);
  TEST_ASSERT_EQUAL_INT(1, BLEMidiServer.count("cc120=0"));
  BLEMidiServer.connected = false;
  upd(e, midiData(60), 20);
  TEST_ASSERT_EQUAL_INT(-1, e.getActiveNote());
  BLEMidiServer.connected = true;
  upd(e, midiData(60), 30);
  TEST_ASSERT_EQUAL_INT(2, BLEMidiServer.count("cc120=0"));
  TEST_ASSERT_EQUAL_INT(2, BLEMidiServer.count("cc123=0"));
  TEST_ASSERT_EQUAL_INT(2, BLEMidiServer.count("on60"));
}

int main(int argc, char **argv) {
  UNITY_BEGIN();

  RUN_TEST(test_touch_constructor_valid_port_sets_selected_port);
  RUN_TEST(test_touch_constructor_invalid_port_leaves_selected_port_unset);
  RUN_TEST(test_touch_get_sensor_value_low_returns_zero);
  RUN_TEST(test_touch_get_sensor_value_high_normalizes_to_one);

  RUN_TEST(test_hall_constructor_valid_port_sets_selected_port);
  RUN_TEST(test_hall_constructor_invalid_port_leaves_selected_port_unset);
  RUN_TEST(test_hall_get_sensor_value_invalid_port_returns_zero);
  RUN_TEST(test_hall_get_sensor_value_applies_exponential_filter);

  RUN_TEST(test_scale_selector_returns_negative_one_when_no_finger_active);
  RUN_TEST(test_scale_selector_finger1_selects_scale_zero);
  RUN_TEST(test_scale_selector_finger2_selects_scale_one);
  RUN_TEST(test_scale_selector_finger3_selects_scale_two);
  RUN_TEST(test_scale_selector_finger3_has_priority_over_finger1);

  RUN_TEST(test_sustain_selector_inactive_with_zero_fingers);
  RUN_TEST(test_sustain_selector_inactive_with_one_finger);
  RUN_TEST(test_sustain_selector_active_with_two_fingers);
  RUN_TEST(test_sustain_selector_active_with_three_fingers);

  RUN_TEST(test_setup_gesture_inactive_when_not_all_fingers_active);
  RUN_TEST(test_setup_gesture_active_when_all_fingers_active);

  RUN_TEST(test_gyro_note_selector_within_throttle_window_ignores_sensor);
  RUN_TEST(test_gyro_note_selector_requires_two_ticks_before_accepting_new_note);
  RUN_TEST(test_gyro_note_selector_clamps_out_of_range_angle);
  RUN_TEST(test_gyro_note_selector_custom_range_changes_mapping);

  RUN_TEST(test_expression_selector_first_significant_reading_is_accepted);
  RUN_TEST(test_expression_selector_stable_reading_stays_the_same);
  RUN_TEST(test_expression_selector_first_reading_of_zero_is_accepted);
  RUN_TEST(test_expression_selector_custom_range_changes_mapping);

  RUN_TEST(test_scale_note_selector_gate_closed_when_gyro_not_ready);
  RUN_TEST(test_scale_note_selector_resolves_note_when_both_ready);
  RUN_TEST(test_scale_note_selector_gate_closed_when_no_finger_active);
  RUN_TEST(test_scale_note_selector_returns_no_note_without_scales);
  RUN_TEST(test_scale_note_selector_returns_no_note_for_unset_memory_value);
  RUN_TEST(test_blemidi_sustain_entered_while_note_playing_does_not_leak_note);
  RUN_TEST(test_blemidi_sustain_holds_current_note_while_tilting);
  RUN_TEST(test_blemidi_never_sends_invalid_note_number);
  RUN_TEST(test_blemidi_note_change_turns_previous_note_off);
  RUN_TEST(test_blemidi_sustain_release_without_note_turns_note_off);
  RUN_TEST(test_blemidi_silence_cleanup_resends_note_off_and_all_notes_off);
  RUN_TEST(test_blemidi_expression_not_sent_while_silent);
  RUN_TEST(test_blemidi_expression_never_mutes_volume);
  RUN_TEST(test_blemidi_expression_full_scale_reaches_127);
  RUN_TEST(test_blemidi_expression_rate_limited_to_10ms_and_final_value_arrives);
  RUN_TEST(test_blemidi_expression_ignores_changes_below_min_step);
  RUN_TEST(test_blemidi_note_attack_carries_current_expression_immediately);
  RUN_TEST(test_blemidi_connection_loss_resets_state_and_reconnect_cleans_receiver);

  return UNITY_END();
}
