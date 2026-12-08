# Application icon

Original AI-generated book/tree emblem, created for this project on 2026-09-28
using the built-in image generator, without reference images. No original game
artwork, logos or screenshots were used. `app-icon.png` (256 px) and the
multi-resolution `app-icon.ico` are mechanical packaging of the generated image.
Both the launcher and native host use the same artwork.

To the extent contributors hold copyright in these two icon files, they waive
those rights under CC0-1.0. AI generation does not guarantee copyright protection
or eliminate every possible third-party claim. These assets do not imply
endorsement by the original game's publisher. This statement does not license
any original game material.

Generation prompt:

Use case: logo-brand. Asset type: original Windows desktop application icon for an open-source fantasy RPG recompilation launcher. Design a new independent emblem: a bold gilded open storybook whose two pages rise into a small balanced branching tree, with a tiny warm light at its center. Deep dark teal rounded-square background, restrained antique gold and ivory, simple substantial silhouettes and clean edges, very readable at 32 pixels, centered, generous safe margins. Polished flat-to-subtle-relief icon, not a busy illustration. Square image. No text, letters, digits, characters, faces, weapons, existing brand marks, game imagery, familiar game logos or watermarks. Do not copy any franchise artwork. No reference images.

Use `tools/create_app_icon.ps1` to package a supplied project-owned image as PNG/ICO.

Review follow-up: keep this icon for now. A future replacement should be a
simple hand-authored vector mark (for example a flat open-book silhouette),
with a small palette and no ornamental AI-image detail or original game artwork.

## Western GUI font

Alegreya Sans Medium comes from [Huerta Tipográfica's Alegreya Sans project](https://github.com/huertatipografica/Alegreya-Sans). The bundled TTF and SIL Open Font License come from the [Google Fonts snapshot](https://github.com/google/fonts/tree/4662aa00aa3cbe69de11428b65ead922c2ab9683/ofl/alegreyasans).

On Linux or Windows, install `pillow`, `numpy`, and `fonttools` in your Python environment. Generate the three font sizes from the original Western files in your own game data.

```sh
python tools/bake_gui_fonts.py /path/to/content/data/language/en-uk/fonts /path/to/new-fonts
```

Pass `--font /path/to/typeface.ttf` to use a local TTF or OTF licensed for the intended use. The converter defaults to a 4× atlas. Pass `--atlas-scale 2` to generate the smaller atlas with identical text metrics. Both sizes use the new font's letter proportions and spacing and preserve the original line heights and character map. Missing characters use glyphs from the input files. To use the result, keep a backup of the three original `gui_*.bft` files and replace them in a separate build's `data/language/en-uk/fonts` directory. Restore those backups to return to the original fonts. Generated files contain data from the game and stay local.
