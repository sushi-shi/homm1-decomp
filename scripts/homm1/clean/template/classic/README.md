# Heroes of Might and Magic — Buka 2003 source, reading view

The generated C++ source of the 2003 Buka edition of Heroes of Might and Magic
(`HEROES.EXE`) and its scenario editor (`EDITOR.EXE`, `src/EDITOR/`) with their
text written out in Russian. Every text reference of the source tree is
replaced by the Russian string the retail program shows, as readable UTF-8.
Types, enums and code are those of `source-buka-2003`.

## Branches

This branch, `classic-buka-2003`, is generated and nothing is built on it. The
[branch list](https://github.com/sushi-shi/homm1-decomp/tree/decomp-buka-2003#branches) is on `decomp-buka-2003`.

## Reading, not building

This view is for reading. Its strings are UTF-8, while the retail program
stores them as Windows-1251; the original compiler copies string bytes as
written, so the files would not compile to the retail text. To build, use
`source-buka-2003`, which keeps the text in a Russian and English catalog and
compiles either language with the original Visual C++ 6.0 SP5 toolchain.

## Regeneration

`decomp-buka-2003` generates this branch with `homm1 clean --variant classic`.
Make source changes there and regenerate; do not edit this branch by hand.

## License

Original project contributions are dedicated to the public domain under
[CC0 1.0](LICENSE), to the extent of the contributors' rights. This does not
grant rights to New World Computing's or Buka's game or to the Microsoft, RAD
Game Tools or other third-party material it uses. Game assets are not included.
