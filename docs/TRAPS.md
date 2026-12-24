# 3dGraph traps
- `Unity3D/Temp`, `*.swp` and `Urho3D.log` files are committed by accident; they are noise.
- `graph/math.h` declares `math()` which clashes in spirit with `<math.h>`; `graph/math.cpp` needs Octave headers.
- Resolution in `core/` means number of POINTS per axis (both end points included), not number of cells.
