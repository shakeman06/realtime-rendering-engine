#!/bin/zsh
# Builds a Release .app and .dmg into dist/.
# Usage: scripts/package-macos.sh   (set QT_DIR if Qt is not in ~/Qt/6.9.3/macos)
set -euo pipefail

ROOT=${0:A:h:h}
QT_DIR=${QT_DIR:-$HOME/Qt/6.9.3/macos}
BUILD_DIR=${BUILD_DIR:-${TMPDIR:-/tmp}/realtime-rendering-engine-release}
APP_NAME="Realtime Rendering Engine"
DIST="$ROOT/dist"

cmake -S "$ROOT" -B "$BUILD_DIR" -G Ninja \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_PREFIX_PATH="$QT_DIR" \
    -DCMAKE_OSX_DEPLOYMENT_TARGET=12.0 \
    -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64"
cmake --build "$BUILD_DIR"

STAGE="$BUILD_DIR/stage"
rm -rf "$STAGE" "$DIST"
mkdir -p "$STAGE" "$DIST"
ditto --norsrc --noextattr "$BUILD_DIR/RealtimeRenderingEngine.app" "$STAGE/$APP_NAME.app"
"$QT_DIR/bin/macdeployqt" "$STAGE/$APP_NAME.app"
xattr -cr "$STAGE/$APP_NAME.app"
codesign --force --deep --sign - "$STAGE/$APP_NAME.app"
codesign --verify --deep --strict "$STAGE/$APP_NAME.app"
ln -s /Applications "$STAGE/Applications"

hdiutil create -volname "$APP_NAME" -srcfolder "$STAGE" -ov -format UDZO \
    "$DIST/RealtimeRenderingEngine-macOS.dmg"
ditto "$STAGE/$APP_NAME.app" "$DIST/$APP_NAME.app"

echo "Done: $DIST/RealtimeRenderingEngine-macOS.dmg"
