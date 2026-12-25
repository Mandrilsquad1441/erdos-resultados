#!/bin/zsh
# run a command at ~50% duty cycle (stops/continues only the process started here, by PID)
out=$1; shift
nice -n 10 "$@" >> $out 2>&1 &
pid=$!
while kill -0 $pid 2>/dev/null; do sleep 1; kill -STOP $pid 2>/dev/null; sleep 1; kill -CONT $pid 2>/dev/null; done
