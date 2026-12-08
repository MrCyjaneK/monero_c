#!/bin/bash

cd "$(realpath $(dirname $0))"

repo="$1"

if [[ "x$repo" == "x" ]];
then
    echo "Usage: $0 monero/wownero/beldex"
    exit 1
fi

if [[ "x$repo" != "xwownero" && "x$repo" != "xmonero" && "x$repo" != "xbeldex" ]];
then
    echo "Usage: $0 monero/wownero/beldex"
    echo "Invalid target given, only monero and wownero are supported targets"
fi

if [[ ! -d "$repo" ]]
then
    echo "no '$repo' directory found. clone with --recursive or run:"
    echo "$ git submodule init && git submodule update --force";
    exit 1
fi

if [[ -f "$repo/.patch-applied" ]];
then
    echo "$repo/.patch-applied file exist. manual investigation recommended."
    exit 0
fi

set -e
cd $repo

# These paths are already checked out by `git submodule update --recursive`.
# The patches replace that gitlink with a symlink, and git am cannot rmdir
# a non-empty submodule directory.
case "$repo" in
    monero)  rm -rf external/randomx ;;
    wownero) rm -rf external/randomwow ;;
    zano)    rm -rf src/gui/qt-daemon/layout ;;
esac

git am -3 --whitespace=fix --reject ../patches/$repo/*.patch

git submodule init
git submodule update --init --recursive --force

find -L . -name "*.S" -o -name "*.s" -type f | while read -r file; do
    if ! grep -q "\.note\.GNU-stack" "$file"; then
        echo "Adding conditional .note.GNU-stack section to: $file"
        echo "" >> "$file"
        echo "#ifdef __linux__" >> "$file"
        echo ".section .note.GNU-stack,\"\",@progbits" >> "$file"
        echo "#endif" >> "$file"
        git add "$file" || true
    fi
done
if ! git diff --cached --quiet; then
    git commit -m "Add .note.GNU-stack section to assembly files"
fi

git am -3 <<EOF
From e56dd6cd0fb1a5e55d3cb08691edf24b26d65299 Mon Sep 17 00:00:00 2001
From: Czarek Nakamoto <cyjan@mrcyjanek.net>
Date: Fri, 20 Dec 2024 09:18:08 +0100
Subject: [PATCH] add .patch-applied

---
 .patch-applied | 0
 1 file changed, 0 insertions(+), 0 deletions(-)
 create mode 100644 .patch-applied

diff --git a/.patch-applied b/.patch-applied
new file mode 100644
index 000000000..e69de29bb
-- 
2.39.5 (Apple Git-154)
EOF

echo "you are good to go!"
