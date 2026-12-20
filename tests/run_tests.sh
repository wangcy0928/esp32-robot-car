#!/bin/sh
# Host-side tests: compile the v3 firmware against stub ESP32 headers and replay
# the scenarios behind fixes 1-6.
set -e
cd "$(dirname "$0")"
gen() { python3 - "$1" "$2" <<'PY'
import re,sys
s=open(sys.argv[1]).read()
protos=re.findall(r'^((?:void|int|bool|float|uint32_t|uint8_t)\s+\w+\([^;{)]*\))\s*\{',s,re.M)
i=s.index('#include <WebServer.h>')+len('#include <WebServer.h>')
open(sys.argv[2],'w').write('#include "Arduino.h"\n'+s[:i]+'\n'+''.join(p+';\n' for p in protos)+s[i:])
PY
}
gen ../firmware/robot_car/robot_car.ino v3.cpp
for v in v3; do
  echo "===== firmware"; D=""; [ $v = v3 ] && D="-DV3"
  g++ -std=gnu++17 -w -Istubs -I../firmware/robot_car $D -DSRC="\"$v.cpp\"" -include Arduino.h harness.cpp -o h_$v
  ./h_$v
done
