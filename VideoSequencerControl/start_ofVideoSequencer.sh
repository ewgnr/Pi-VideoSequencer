#!/bin/bash
# Move to the folder where the executable lives
cd /home/raspberry/of_v0.12.0_linuxaarch64_release/apps/myApps/ofVideoSequencerControl_3/bin

# Run the app and log output for debugging
./ofVideoSequencerControl_3 > ~/ofVideoSequencer.log 2>&1
