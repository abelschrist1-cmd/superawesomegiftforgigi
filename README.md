Gigi — C++ pixel-art experience

The visual engine is written in C++17 and compiled to WebAssembly with Emscripten. The browser shell handles only the welcome button, reveal timing and copying the engine framebuffer to a crisp canvas.

Build: the GitHub Action named Build C++ WebAssembly engine compiles src/engine.cpp and writes browser assets into public/.

Native compiler check: g++ -std=c++17 -O2 -Wall -Wextra -pedantic -c src/engine.cpp -o /tmp/gigi-engine.o

Reveal sequence: black-and-white welcome screen; rainbow bitmap lettering; complete text fade; five-rose pixel bouquet with stepped leaf poses.

The bouquet uses a short framebuffer fade-in and four stepped sprite poses for the leaves and rose heads.

Render serves the generated root-level index.html, engine.js and engine.wasm files.

Typography polish: complete the Y glyph and centre the GIGI line.

Build target: cpp-wasm-glyphfix.

Builds are serialized so generated WebAssembly artifacts cannot race each other.

The final reveal now composites the transparent gigi-bouquet.png asset over the C++-rendered background after the rainbow message fades.
