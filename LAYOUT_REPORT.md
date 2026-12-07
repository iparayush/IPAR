# IPAR Website Layout Width Report

**Branch:** `website/layout-width` (branched from `website/ui-polish`)  
**Preview Server:** `http://127.0.0.1:8766/`

---

## 1. Root Cause Found

1. **Narrow global container (`--max-w: 1120px`):** All sections, header, hero, and footer used `.container { width: min(1120px, calc(100% - 2rem)); }`, leaving ~160px empty margins on each side at `1440px` and ~400px+ at `1920px`.
2. **Flat uniform section backgrounds:** Content bands lacked full-width (`width: 100%`) alternating background fills (`--bg` / `--bg-band`), making side spaces look unused on ultra-wide viewports.
3. **Single-column long documentation pages:** `tour.html`, `reference.html`, `book.html`, and `internals.html` lacked a desktop two-column sticky Table of Contents + `70ch` prose layout.
4. **Mobile `360px` CSS Grid intrinsic expansion:** Single-column mobile rules using `grid-template-columns: 1fr` (which implies `minmax(auto, 1fr)`) allowed wide `<select>`, `<pre>`, and quick-install lines inside grids to expand past `360px` unless constrained with `minmax(0, 1fr)` and `min-width: 0`.

---

## 2. Files Changed & Fixes Implemented

- [website/assets/styles.css](website/assets/styles.css):
  - Added `--container: 1280px`, `--container-wide: 1440px`, `--gutter: clamp(16px, 4vw, 48px)`, and `--bg-band`.
  - `.container` (`1280px`) for regular sections; `.container-wide` (`1440px`) for `.site-header` and Home `.page-hero`.
  - Full-width (`width: 100%`, zero horizontal overflow) alternating section bands (`main > section.section:nth-of-type(even)` and `.site-footer` using `--bg-band` with `1px` borders).
  - Sticky left TOC (`.docs-toc`, `240px`) + `.docs-article` (`.docs-prose { max-width: 70ch; }`) via `.docs-shell`.
  - "Why IPAR" responsive `4 / 2 / 1` grid (`1100px+`, `640px–1099px`, `< 640px`) and `.grid-auto-fill` (`repeat(auto-fill, minmax(280px, 1fr))`) for Examples & Reference cards.
  - Replaced mobile `1fr` tracks with `minmax(0, 1fr)`, added `min-width: 0` on all grid children, fixed light-mode contrast inside `.hero-quick-install code`, and made `.code-head` wrap cleanly on narrow screens.
- [website/index.html](website/index.html), [website/examples.html](website/examples.html), [website/tour.html](website/tour.html), [website/reference.html](website/reference.html), [website/book.html](website/book.html), [website/internals.html](website/internals.html), [website/get-started.html](website/get-started.html), [website/roadmap.html](website/roadmap.html), [website/404.html](website/404.html): updated header `.container-wide`, hero `.container-wide`, `.grid-auto-fill`, and 2-column `.docs-shell`.
- [website/assets/site.js](website/assets/site.js): added optional `?theme=light|dark` support in `resolveInitialTheme()` for deterministic multi-theme verification.

---

## 3. Multi-Viewport & Quality Verification

### Responsive Overflow & Gutter Check (`360px` – `2560px`, Dark & Light Mode)
Verified programmatically in headless Chrome DevTools across all 7 widths for `index.html` and `tour.html` (28 combinations) plus `360px` & `1280px` on all 7 remaining pages:
- **Horizontal overflow (`scrollWidth > innerWidth`):** `0` failures (`scrollWidth === innerWidth` on every viewport & page).
- **Console / runtime JS errors across all 9 pages:** `0`.
- **Measured Home margins:** `16px` (`360px`), `31px` (`768px`), `41px` (`1024px`), `48px` (`1280px` & `1440px`), `240px` (`1920px`), `560px` (`2560px`, centered `1440px` container with full-bleed band backgrounds filling sides).

### Lighthouse (`http://127.0.0.1:8766/`)
- **Performance:** `100`
- **Accessibility:** `100`
- **Best Practices:** `100`
- **SEO:** `100`

### Screenshots (`website/screenshots/`)
- Before: `before-home-1440.png`, `before-tour-1440.png`
- After UI Polish: `after-ui-home-1440.png`, `after-ui-tour-1440.png`, `after-ui-examples-1440.png`, `after-ui-reference-1440.png`
- After Layout Width (28 responsive dark/light captures): `layout-{home,tour}-{360,768,1024,1280,1440,1920,2560}-{dark,light}.png`
