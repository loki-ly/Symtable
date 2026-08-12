








STUDENT_ID="22299282"
INPUT_FILE="${1:-input.c}"
EXE_NAME="${STUDENT_ID}_lab2.exe"
LOG_FILE="${STUDENT_ID}_log.txt"

if [ ! -f "$INPUT_FILE" ]; then
    echo "Input file not found: $INPUT_FILE"
    echo "Usage: bash script.sh [input_file.c]"
    exit 1
fi

if command -v win_bison >/dev/null 2>&1; then
    BISON_BIN="$(command -v win_bison)"
    FLEX_BIN="$(command -v win_flex)"
elif [ -f "/c/Flex Windows/win_bison.exe" ] && [ -f "/c/Flex Windows/win_flex.exe" ]; then
    BISON_BIN="/c/Flex Windows/win_bison.exe"
    FLEX_BIN="/c/Flex Windows/win_flex.exe"
elif command -v bison >/dev/null 2>&1; then
    BISON_BIN="$(command -v bison)"
    FLEX_BIN="$(command -v flex)"
else
    echo "Bison/Flex toolchain not found. Install Flex Windows or use PowerShell with the Windows executables."
    exit 1
fi

"$BISON_BIN" -d --debug --verbose -o y.tab.c "${STUDENT_ID}.y"

echo 'Generated the parser C file as well the header file'
"$(which g++)" -w -c -o y.o y.tab.c
echo 'Generated the parser object file'
"$FLEX_BIN" -o lex.yy.c "${STUDENT_ID}.l"
echo 'Generated the scanner C file'
"$(which g++)" -fpermissive -w -c -o l.o lex.yy.c
echo 'Generated the scanner object file'
"$(which g++)" y.o l.o -o "$EXE_NAME"

echo 'All ready, running'
./"$EXE_NAME" "$INPUT_FILE"

echo 'logfile'
cat "$LOG_FILE"
