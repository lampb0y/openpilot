import sys
import threading

from openpilot.cereal import messaging
from openpilot.common.hardware import HARDWARE, hw
from openpilot.common.params import Params


_control_state = threading.local()


def is_onroad(params: Params) -> bool:
  # This branch publishes IsOffroad. Treat an unavailable state as onroad.
  return params.get("IsOffroad") is not True


def is_engaged(params: Params) -> bool:
  if not is_onroad(params):
    return False
  if not hasattr(_control_state, "subscriber"):
    _control_state.subscriber = messaging.SubMaster(["selfdriveState", "selfdriveStateSP"])
  sm = _control_state.subscriber
  sm.update(0)
  # Block device actions until both publishers report a current, valid state.
  return not (sm.all_alive() and sm.all_valid()) or bool(sm["selfdriveState"].enabled or sm["selfdriveStateSP"].mads.enabled)


def main() -> None:
  # SunnyConf still imports Paths from its old location. Scope the alias to this process.
  sys.modules["openpilot.system.hardware.hw"] = hw
  from openpilot.sunnyconf.daemon import device, drives, main as daemon, server

  device.device_type = HARDWARE.get_device_type
  drives._onroad = lambda: is_onroad(Params())
  server.is_onroad = is_onroad
  server.is_engaged = is_engaged
  daemon.main()
