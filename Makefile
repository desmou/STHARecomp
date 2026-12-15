# SPDX-License-Identifier: GPL-3.0-only
# Shining the Holy Ark (Sega Saturn) on satrecomp. The rules are the toolkit's (satrecomp/build.mk).
# local.mk (not in git) can say where your disc image is:  DISC = /path/to/Shining the Holy Ark (USA).cue
# Without make (plain Windows), tools/dev.py does the same steps.
GAME ?= holyark
SR ?= satrecomp
-include local.mk
include $(SR)/build.mk
