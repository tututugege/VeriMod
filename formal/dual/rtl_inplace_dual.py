#!/usr/bin/env python3
"""Forwarding shim: hardened dual-mode planner has been merged into r2m/tools/rtl_inplace.py."""
import os, sys
from pathlib import Path
TARGET = Path(__file__).resolve().parents[2] / "tools" / "rtl_inplace.py"
os.execv(sys.executable, [sys.executable, str(TARGET)] + sys.argv[1:])
