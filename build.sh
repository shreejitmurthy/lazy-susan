FILE="premake5.lua"
HASH_FILE="/tmp/premake5.sha256"

CURRENT_HASH=$(shasum -a 256 "$FILE" | awk '{print $1}')

makerun() {
    make -C build
    ./build/lazysusan
}

if [ -f "$HASH_FILE" ]; then
    OLD_HASH=$(cat "$HASH_FILE")
    if [ "$CURRENT_HASH" != "$OLD_HASH" ]; then
        premake5 gmake
    fi
    makerun
fi

echo "$CURRENT_HASH" > "$HASH_FILE"
