#!/usr/bin/env python3
from itertools import chain
import json
import os
from pathlib import Path
from openpilot.common.basedir import BASEDIR
from openpilot.system.ui.lib.multilang import SYSTEM_UI_DIR, UI_DIR, TRANSLATIONS_DIR, multilang
from openpilot.selfdrive.ui.translations.potools import POEntry, extract_strings, generate_pot, merge_po, init_po

LANGUAGES_FILE = os.path.join(str(TRANSLATIONS_DIR), "languages.json")
POT_FILE = os.path.join(str(TRANSLATIONS_DIR), "app.pot")
ALERT_SOURCES = (
  "openpilot/selfdrive/selfdrived/events.py",
  "openpilot/sunnypilot/selfdrive/selfdrived/events.py",
  "openpilot/sunnypilot/selfdrive/selfdrived/events_base.py",
)
OFFROAD_ALERTS_FILE = "openpilot/selfdrive/selfdrived/alerts_offroad.json"


def build_catalog():
  files = list(ALERT_SOURCES)
  for root, _, filenames in chain(os.walk(SYSTEM_UI_DIR),
                                  os.walk(os.path.join(str(UI_DIR), "widgets")),
                                  os.walk(os.path.join(str(UI_DIR), "layouts")),
                                  os.walk(os.path.join(str(UI_DIR), "onroad")),
                                  os.walk(os.path.join(str(UI_DIR), "mici")),
                                  os.walk(os.path.join(str(UI_DIR), "sunnypilot", "mici"))):
    for filename in filenames:
      if filename.endswith(".py"):
        files.append(os.path.relpath(os.path.join(root, filename), BASEDIR))

  # Extract translatable strings and generate .pot template
  entries = {entry.msgid: entry for entry in extract_strings(files, BASEDIR)}
  offroad_alerts = json.loads((Path(BASEDIR) / OFFROAD_ALERTS_FILE).read_text(encoding="utf-8"))
  for alert in offroad_alerts.values():
    text = alert["text"]
    entry = entries.setdefault(text, POEntry(msgid=text))
    if OFFROAD_ALERTS_FILE not in entry.source_refs:
      entry.source_refs.append(OFFROAD_ALERTS_FILE)
  return sorted(entries.values(), key=lambda entry: entry.msgid)


def update_translations():
  entries = build_catalog()
  generate_pot(entries, POT_FILE)

  # Generate/update translation files for each language
  for name in multilang.languages.values():
    po_file = os.path.join(str(TRANSLATIONS_DIR), f"app_{name}.po")
    if os.path.exists(po_file):
      merge_po(po_file, POT_FILE)
    else:
      init_po(POT_FILE, po_file, name)


if __name__ == "__main__":
  update_translations()
