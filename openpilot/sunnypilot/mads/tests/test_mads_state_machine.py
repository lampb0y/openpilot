"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""


from openpilot.cereal import custom, log
from openpilot.common.realtime import DT_CTRL
from openpilot.sunnypilot.mads.state import StateMachine, SOFT_DISABLE_TIME
from openpilot.selfdrive.selfdrived.events import ET, NormalPermanentAlert, Events
from openpilot.sunnypilot.selfdrive.selfdrived.events import EventsSP, EVENTS_SP
from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.test.replay_driver_monitoring import driver_monitoring_replay_input

State = custom.ModularAssistiveDrivingSystem.ModularAssistiveDrivingSystemState
EventName = log.OnroadEvent.EventName
EventNameSP = custom.OnroadEventSP.EventName

# The event types that maintain the current state
MAINTAIN_STATES = {State.enabled: (None,), State.disabled: (None,), State.softDisabling: (ET.SOFT_DISABLE,),
                   State.paused: (None,), State.overriding: (ET.OVERRIDE_LATERAL,)}
ALL_STATES = (State.schema.enumerants.values())
# The event types checked in DISABLED section of state machine
ENABLE_EVENT_TYPES = (ET.ENABLE, ET.OVERRIDE_LATERAL)


def make_event(event_types):
  event = {}
  for ev in event_types:
    event[ev] = NormalPermanentAlert("alert")
  EVENTS_SP[0] = event  # type: ignore[assignment] # ty: ignore[invalid-assignment]
  return 0


class MockMADS:
  def __init__(self, mocker):
    self.selfdrive = mocker.MagicMock()
    self.selfdrive.state_machine = mocker.MagicMock()
    self.selfdrive.events = Events()
    self.selfdrive.events_sp = EventsSP()


class TestMADSStateMachine(OpenpilotTestCase):
  def setup_method(self):
    mocker = self._fixture("mocker")
    self.mads = MockMADS(mocker)
    self.state_machine = StateMachine(self.mads)
    self.events = self.mads.selfdrive.events
    self.events_sp = self.mads.selfdrive.events_sp
    self.mads.selfdrive.state_machine.soft_disable_timer = int(SOFT_DISABLE_TIME / DT_CTRL)

  def clear_events(self):
    self.events.clear()
    self.events_sp.clear()

  def test_driver_monitoring_timeout_does_not_disengage_active_mads(self):
    for alert in (EventName.driverDistracted3, EventName.driverUnresponsive3):
      with self.subTest(alert=alert):
        self.clear_events()
        self.state_machine.state = State.enabled
        self.events.add(alert)
        self.events.add(EventName.tooDistracted)

        assert self.state_machine.update() == (True, True)

        self.events_sp.add(EventNameSP.lkasDisable)
        assert self.state_machine.update() == (False, False)

  def test_driver_monitoring_replay_mute(self):
    msg = log.Event.new_message(logMonoTime=123, valid=True)
    dm = msg.init("driverMonitoringState")
    dm.activePolicy = "vision"
    dm.isRHD = True
    dm.alertLevel = "three"
    dm.lockout = True
    dm.alwaysOnLockout = True
    dm.noResponseForceDecel = True
    dm.visionPolicyState.isDistracted = True
    dm.visionPolicyState.distractedTypes.eye = True
    dm.visionPolicyState.distractedTypes.sleep = True
    dm.visionPolicyState.uncertainOffroadAlertPercent = 100
    recorded = msg.as_reader()

    for mute in (False, True):
      with self.subTest(mute=mute):
        replay = driver_monitoring_replay_input(recorded, mute)
        assert replay.logMonoTime == 123 and replay.valid
        replay_dm = replay.driverMonitoringState
        assert replay_dm.isRHD and replay_dm.activePolicy == "vision"
        if mute:
          assert replay_dm.alertLevel == "none"
          assert not replay_dm.lockout and not replay_dm.alwaysOnLockout
          assert not replay_dm.noResponseForceDecel
          assert not replay_dm.visionPolicyState.isDistracted
          assert not replay_dm.visionPolicyState.distractedTypes.eye
          assert not replay_dm.visionPolicyState.distractedTypes.sleep
          assert replay_dm.visionPolicyState.uncertainOffroadAlertPercent == 0
        else:
          assert replay is recorded

        self.clear_events()
        self.state_machine.state = State.paused
        # Mock selfdrived's monitoring event production using the replay input.
        if replay_dm.lockout or replay_dm.alwaysOnLockout:
          self.events.add(EventName.tooDistracted)
        self.events_sp.add(EventNameSP.silentLkasEnable)
        assert self.state_machine.update() == (True, mute)

        self.events_sp.add(EventNameSP.lkasDisable)
        assert self.state_machine.update() == (False, False)

    assert recorded.driverMonitoringState.alertLevel == "three"

  def test_immediate_disable(self):
    for state in ALL_STATES:
      for et in MAINTAIN_STATES[state]:
        self.events_sp.add(make_event([et, ET.IMMEDIATE_DISABLE]))
        self.state_machine.state = state
        self.state_machine.update()
        assert State.disabled == self.state_machine.state
        self.clear_events()

  def test_user_disable(self):
    for state in ALL_STATES:
      for et in MAINTAIN_STATES[state]:
        self.events_sp.add(make_event([et, ET.USER_DISABLE]))
        self.state_machine.state = state
        self.state_machine.update()
        assert State.disabled == self.state_machine.state
        self.clear_events()

  def test_user_disable_to_paused(self):
    paused_events = (EventNameSP.silentLkasDisable, )
    for state in ALL_STATES:
      for et in MAINTAIN_STATES[state]:
        self.events_sp.add(make_event([et, ET.USER_DISABLE]))
        for en in paused_events:
          self.events_sp.add(en)
          self.state_machine.state = state
          self.state_machine.update()
          final_state = State.paused if self.events_sp.has(en) and state != State.disabled else State.disabled
          assert self.state_machine.state == final_state
          self.clear_events()

  def test_soft_disable(self):
    for state in ALL_STATES:
      for et in MAINTAIN_STATES[state]:
        self.events_sp.add(make_event([et, ET.SOFT_DISABLE]))
        self.state_machine.state = state
        self.state_machine.update()
        assert self.state_machine.state == State.disabled if state == State.disabled else State.softDisabling
        self.clear_events()

  def test_soft_disable_timer(self):
    self.state_machine.state = State.enabled
    self.events_sp.add(make_event([ET.SOFT_DISABLE]))
    self.state_machine.update()
    for _ in range(int(SOFT_DISABLE_TIME / DT_CTRL)):
      assert self.state_machine.state == State.softDisabling
      self.mads.selfdrive.state_machine.soft_disable_timer -= 1
      self.state_machine.update()

    assert self.state_machine.state == State.disabled
    self.clear_events()

  def test_no_entry(self):
    for et in ENABLE_EVENT_TYPES:
      self.events_sp.add(make_event([ET.NO_ENTRY, et]))
      self.state_machine.update()
      assert self.state_machine.state == State.disabled
      self.clear_events()

  def test_no_entry_paused(self):
    self.state_machine.state = State.paused
    self.events_sp.add(make_event([ET.NO_ENTRY]))
    self.state_machine.update()
    assert self.state_machine.state == State.paused
    self.clear_events()

  def test_override_lateral(self):
    self.state_machine.state = State.enabled
    self.events_sp.add(make_event([ET.OVERRIDE_LATERAL]))
    self.state_machine.update()
    assert self.state_machine.state == State.overriding
    self.clear_events()

  def test_paused_to_enabled(self):
    self.state_machine.state = State.paused
    self.events_sp.add(make_event([ET.ENABLE]))
    self.state_machine.update()
    assert self.state_machine.state == State.enabled
    self.clear_events()

  def test_maintain_states(self):
    for state in ALL_STATES:
      for et in MAINTAIN_STATES[state]:
        self.state_machine.state = state
        self.events_sp.add(make_event([et]))
        self.state_machine.update()
        assert self.state_machine.state == state
        self.clear_events()
