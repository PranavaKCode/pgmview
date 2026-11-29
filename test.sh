#!/bin/bash
# Author - Pranava Kumar
# makes some good and some broken pgm files and checks that pgmview
# accepts the good ones and gives an error for the broken ones.
# usage: ./test.sh   (after make)

viewer=../pgmview
fails=0

# check "what we test" expected_exit command...
check() {
    what=$1
    want=$2
    shift 2
    "$@" > out.txt 2> err.txt
    got=$?
    if [ $got -eq $want ]; then
        echo "ok    $what"
    else
        echo "FAIL  $what (exit $got, wanted $want)"
        cat err.txt
        fails=$((fails + 1))
    fi
}

mkdir -p test_files
cd test_files || exit 1

# good files (printf writes the pixel bytes in octal)
printf 'P5\n4 2\n255\n\000\100\200\377\377\200\100\000' > good.pgm
printf 'P5\n1 1\n255\n\200' > tiny.pgm
printf 'P5\n640 480\n255\n' > big.pgm
head -c 307200 /dev/zero >> big.pgm
printf 'P5\n2 2\n15\n\000\005\012\017' > maxval15.pgm

# broken files
printf 'P2\n2 2\n255\n0 0 0 0\n' > ascii.pgm
printf 'P6\n1 1\n255\n\000\000\000' > color.ppm
printf 'P5\n2 2\n65535\n\000\000\000\000\000\000\000\000' > deep.pgm
printf 'P5\n0 2\n255\n' > zero.pgm
printf 'P5\n4 4\n255\n\000\000\000' > short.pgm
printf 'this is not a picture\n' > notes.txt
printf '' > empty.pgm

check "a normal pgm loads" 0 $viewer -b good.pgm
check "a 1x1 pgm loads" 0 $viewer -b tiny.pgm
check "a 640x480 pgm loads" 0 $viewer -b big.pgm
check "a pgm with maxval 15 loads" 0 $viewer -b maxval15.pgm
check "plain text pgm (P2) is rejected" 1 $viewer -b ascii.pgm
check "color ppm (P6) is rejected" 1 $viewer -b color.ppm
check "16-bit pgm is rejected" 1 $viewer -b deep.pgm
check "zero width is rejected" 1 $viewer -b zero.pgm
check "missing pixels are rejected" 1 $viewer -b short.pgm
check "a text file is rejected" 1 $viewer -b notes.txt
check "empty file is rejected" 1 $viewer -b empty.pgm
check "missing file is rejected" 1 $viewer -b nothere.pgm

# options
check "-h prints help" 0 $viewer -h
check "17 threads is rejected" 1 $viewer -b -t 17 good.pgm
check "unknown option is rejected" 1 $viewer -x good.pgm
check "no image is rejected" 1 $viewer -t 2

cd ..
if [ $fails -eq 0 ]; then
    echo "all tests passed"
else
    echo "$fails tests failed"
fi
exit $fails
