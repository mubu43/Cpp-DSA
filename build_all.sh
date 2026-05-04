#!/usr/bin/env bash
# Build and run every .cpp file in the repository, one at a time.
# Each file is standalone, so we compile and execute them independently.
set -u

PASS_COUNT=0
FAIL_COUNT=0
FAILED_FILES=()

for source_file in $(find data_structures algorithms -name '*.cpp' | sort); do
    binary_path="/tmp/dsalgo_$(basename "${source_file}" .cpp)"
    echo "================================================================"
    echo "BUILD: ${source_file}"
    if ! g++ -std=c++11 -Wall -Wextra "${source_file}" -o "${binary_path}"; then
        echo "BUILD FAILED: ${source_file}"
        FAIL_COUNT=$((FAIL_COUNT + 1))
        FAILED_FILES+=("${source_file}")
        continue
    fi
    echo "RUN:   ${source_file}"
    if "${binary_path}"; then
        PASS_COUNT=$((PASS_COUNT + 1))
    else
        echo "RUN FAILED: ${source_file}"
        FAIL_COUNT=$((FAIL_COUNT + 1))
        FAILED_FILES+=("${source_file}")
    fi
    rm -f "${binary_path}"
done

echo "================================================================"
echo "Summary: ${PASS_COUNT} passed, ${FAIL_COUNT} failed"
if [[ ${FAIL_COUNT} -gt 0 ]]; then
    echo "Failed files:"
    for file in "${FAILED_FILES[@]}"; do
        echo "  - ${file}"
    done
    exit 1
fi
