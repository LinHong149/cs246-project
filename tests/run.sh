#!/bin/bash
cd "$(dirname "$0")/.." || exit 1
update=0
[ "$1" = "-u" ] && update=1
pass=0
fail=0
for args in tests/*.args; do
    name=${args%.args}
    if [ -f "$name.full" ]; then
        actual=$(./watopoly $(cat "$args") < "$name.in" 2>&1)
    else
        actual=$(./watopoly $(cat "$args") < "$name.in" 2>&1 | grep -vE '^[|_]')
    fi
    if [ $update -eq 1 ]; then
        printf '%s\n' "$actual" > "$name.out"
    elif [ "$actual" = "$(cat "$name.out")" ]; then
        pass=$((pass + 1))
    else
        fail=$((fail + 1))
        echo "FAIL: $(basename "$name")"
        diff <(printf '%s\n' "$actual") "$name.out" | head -20
    fi
done
rm -f tests/saved.tmp
[ $update -eq 1 ] && echo "expected outputs updated" || echo "$pass passed, $fail failed"
[ $fail -eq 0 ]
