# 3dGraph

This is an attempt to visualize graphs via a rudimentary hologram. A simple example of the hologram can be seen here:

<iframe width="560" height="315" src="https://www.youtube.com/embed/61ZALNavXNQ" frameborder="0" allow="accelerometer; autoplay; encrypted-media; gyroscope; picture-in-picture" allowfullscreen></iframe>



I work on this project with a bunch of friends but it is currently on hiatus while we look into more hologram visualizing techniques.

## Status / how to run / what is unverified
- The Urho3D visualiser (`graph/`, `demo/`) is NOT built or tested by anyone any more: it needs the Urho3D engine (and Octave for `graph/math.cpp`), neither of which is covered by CI.
- `core/` is a small C++17 library with no dependencies for the math behind the tickets (grid sampling, block heights, vectors, calculus helpers). Local gate: `scripts/check.sh` (quick: `make -C core check`); `scripts/install-hook.sh` adds it as a git pre-push hook. No GitHub Actions are used.
- Unverified: that `core/` plugs into the Urho3D scenes (no one has wired it in yet), and anything about rendering/holograms. See `docs/STATUS.md`.
