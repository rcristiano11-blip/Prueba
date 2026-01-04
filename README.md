# DL X Gecko Core

“DL X — Más que privacidad. Una experiencia visual del futuro.”

DL X Gecko Core is a futuristic, privacy-first browser shell built around Gecko embedding. This
repository provides the crystal-style UI, core tab/navigation scaffolding, and storage stubs needed
for GeckoView or libxul integration.

## Architecture

```
core/     C++ Gecko session + tab model scaffolding
ui/       Qt 6/QML crystal-neon interface
storage/  SQLite-backed history/bookmarks (stubbed)
config/   JSON config for themes + preferences
assets/   Fonts, icons, and logo placeholders
```

## Highlights

- Multi-tab model with private mode flags
- Navigation callbacks: onLoadStart, onLoadEnd, onError, onSecurityChange
- Crystal glass UI (neon accents, floating navigation bar, soft glows)
- Ready for libxul/GeckoView embedding in `core/GeckoSession`

## Next steps

1. Replace `GeckoSession` with a libxul-backed embedding implementation.
2. Wire the render surface into the QML view (replace the placeholder panel).
3. Implement real history/bookmark persistence in `storage/HistoryStore`.

See [docs/BUILDING.md](docs/BUILDING.md) for build steps.

