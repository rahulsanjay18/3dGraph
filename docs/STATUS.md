# 3dGraph status

## Pick up here
Dec 2026 legacy pass (Claude Sonnet). The renderer cannot be built here (no Urho3D), so new work is a dependency-free math core in `core/`, in stacked PRs:
1. grid sampling (#3) + CI (#27, GitHub Actions instead of Travis)
2. block heights (#6) + graph environment singleton (#23)
3. vectors (#5) + camera ring for rotation (#20)
4. calculus: partial derivative / tangent plane (#9), surface area (#8), triple integral (#11), 3-variable grid (#10), 4D time slider (#12)
Not attempted: #4 (needs a mesh API decision), #13/#14/#19/#22 (need the renderer to verify).

## Verified
`make -C core check` passes with g++ 14 (C++17), also under ASan/UBSan.

## Not verified
Nothing in `core/` has been used by the Urho3D code. The CI file has never run on GitHub.

## Block heights (#6) and environment (#23)
`core/blocks.*`: linear z -> height map, clamped, NaN/inf hidden (height 0); `core/environment.*`: Meyers singleton with bounds, centre, block counts, keyed status lines. The singleton has a `reset()` because tests share it. Neither is used by `graph/main.cpp` yet.

## Vectors (#5) and camera ring (#20)
`core/vector3.*`. INTERPRETATION (please confirm): in `make_arrow`, `absolute_length` true draws the vector at its real length; false multiplies by the graph's display scale. The ticket's 'default 1' is read as default true. `camera_ring` returns the four camera positions; rotation order is x, then y, then z (radians). Cameras are positions only: pointing a camera at the centre is the renderer's job.
