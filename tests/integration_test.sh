#!/usr/bin/env bash
set -euo pipefail

rm -f books.txt
first_output="$(./library <<'INPUT'
1
102
Dune
Frank Herbert
1
101
The Hobbit
J.R.R. Tolkien
3
101
5
102
Aarav Sharma
24017
4
102
7
9
10
INPUT
)"

grep -q "Book added successfully." <<<"$first_output"
grep -q "Book found" <<<"$first_output" || grep -q "The Hobbit" <<<"$first_output"
grep -q "Book issued successfully." <<<"$first_output"
grep -q "Cannot delete an issued book" <<<"$first_output"
grep -q "Aarav Sharma" <<<"$first_output"
test -s books.txt

second_output="$(./library <<'INPUT'
2
6
102
4
102
8
10
INPUT
)"

grep -q "The Hobbit" <<<"$second_output"
grep -q "Book returned successfully." <<<"$second_output"
grep -q "Book deleted successfully." <<<"$second_output"
grep -q "The Hobbit" <<<"$second_output"
rm -f books.txt
echo "Integration test passed."
