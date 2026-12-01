def driver_monitoring_replay_input(msg, mute_driver_monitoring: bool):
  """Provide a neutral monitoring sample while retaining the replay message envelope."""
  if not mute_driver_monitoring or msg.which() != "driverMonitoringState":
    return msg

  replay_msg = msg.as_builder()
  source = msg.driverMonitoringState
  dm = replay_msg.init("driverMonitoringState")
  dm.isRHD = source.isRHD
  dm.rhdCalibration = source.rhdCalibration
  dm.activePolicy = source.activePolicy
  dm.visionPolicyState.awarenessPercent = 100
  dm.wheeltouchPolicyState.awarenessPercent = 100
  return replay_msg.as_reader()
