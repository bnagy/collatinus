# Collatinus

Sources of Collatinus software, the Latin lemmatizer, morphological analyzer and scansion tool.
Sources of version 10 are available on [collatinus-10-src](https://github.com/biblissima/collatinus-10-src).

**Collatinus is a free, open source and multi-OS software (Mac, Windows et Debian GNU/Linux), that is easy to install and use.**

**Download page on the Biblissima website**: [http://outils.biblissima.fr/en/collatinus/](http://outils.biblissima.fr/en/collatinus/) (binaries available for Mac OS, GNU/Linux and Windows).

Collatinus is both a **lemmatiser** and a **morphological analyser for Latin texts**: if a conjugated or declined form of a word is entered, it is capable of finding the correct root word to search for in the dictionary and then displaying its translation into another language, its different meanings, and any other information usually found in dictionaries. 

In practice, Collatinus will be useful mostly for Latin teachers and professors who can quickly generate a complete lexical aid for any text and distribute it to their students. Students often use Collatinus as a reference when reading Latin texts, as they develop their vocabulary and language skills. 

## Main features

* lemmatise a Latin word or a full Latin text
* translate lemmas using the Latin dictionaries included in the application
* display syllable quantities (long and short syllables) and inflection (declension and conjugation)

## Project History

Originally, Collatinus was meant to produce printed documents, and it is still used for this purpose. Further improvements and adjustments were made when it became apparent that many people were using it for other purposes:

1. as a lexical and morphological reference when reading a Latin text disposer,
2. for lexical and stylistic searches,
3. to provide students with exercises based on Latin texts.


## How it Works

Unlike the majority of lemmatisers, which use lists of inflected forms, Collatinus uses a lexicon containing the lemmas and all the necessary information for their inflection. The advantage to this approach is that Collatinus, with its 11,000 lemmas, is capable of recognising over half a million forms. Adding lemmas with spelling variants (such as medieval spellings, for example) would make it possible to recognise all of their inflected forms as well.

Starting from a lemma and its associated flexional endings, Collatinus is also capable of displaying the corresponding inflection tables, which Latin learners may find useful.

Finally, when syllable quantities are known for a given lemma, Collatinus can scan the word and even the entire text. When scanning a text, Collatinus applies the usual rules of elision and hiatus.

## Licence

Collatinus is developed and maintained by Yves Ouvrard and Philippe Verkerk. It is made available under the [GNU GPL v3](http://www.gnu.org/licenses/gpl.html) licence.

## Fork additions: scanner lookup CLI

This fork (`bnagy/collatinus`, branch `Daemon`) adds a small command-line client for callers that need Collatinus's lexical and prosodic lookups without the GUI or the TCP daemon. The original application is unchanged apart from removing the unused `xmlpatterns` module from `collatinus.pro`, which lets the project build with a Qt 5 installation that does not ship that module.

The added files are:

- `src/lookup_main.cpp`: reads words from its arguments or from stdin, one per line, and writes one compact JSON object per word. Unless `--scansions-only` is given, each object also contains the analyses (`form`, `lemma`, `lemma_key`, `pos`, `morpho`, `tag`, `frequency`).
- `collatinus-lookup.pro`: standalone qmake project that links only Qt 5 Core and produces `bin/collatinus-lookup`.
- `src/scandeur.h` and `src/scandeur.cpp`: a public `Scandeur::lookup()` wrapper around `formeq()` that also reports whether the word was found.

`--stream` keeps the lookup process alive: it reads one word per line from stdin and writes and flushes one JSON line per answer, which is suitable for use over a pipe from another program. `--data DIR` overrides the data directory; by default the executable looks in `data/` beside itself (`bin/data/`).

### Build on macOS

Verified on macOS 26.6.2 (arm64) with Qt 5.15.19 installed through MacPorts (`qt5-qtbase`) and Apple clang 21.0.0.

```sh
xcode-select --install          # if the command-line tools are not installed
sudo port install qt5-qtbase
git clone https://github.com/bnagy/collatinus.git
cd collatinus
git checkout Daemon
/opt/local/libexec/qt5/bin/qmake collatinus-lookup.pro -o Makefile.lookup
make -f Makefile.lookup -j"$(sysctl -n hw.ncpu)"
```

If Qt 5 is installed elsewhere, use that installation's `qmake` in place of `/opt/local/libexec/qt5/bin/qmake`. The build writes `bin/collatinus-lookup`; `Makefile.lookup`, `obj-lookup/`, `moc-lookup/` and the binary are ignored by git.

```sh
printf 'tempus\n' | ./bin/collatinus-lookup --scansions-only
# {"found":true,"scansions":["tēmpŭs"],"word":"tempus"}

printf 'capaciores\nlyaeo\n' | ./bin/collatinus-lookup --stream --scansions-only
```

All modifications in this fork remain under the GNU GPL v3, like the rest of Collatinus.
