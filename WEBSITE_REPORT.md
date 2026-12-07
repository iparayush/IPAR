# IPAR Website Redesign Report (`v0.1.0-alpha`)

**Branch:** `website/redesign`  
**Generated:** 2026-12-07

---

## 1. Initial Audit of Existing `website/` (Before Redesign)

Before making changes on `website/redesign`, the pre-existing `website/` folder (`index.html`, `styles.css`, `app.js`) had the following gaps:
- Single-page layout only; missing dedicated pages (`get-started.html`, `tour.html`, `reference.html`, `examples.html`, `book.html`, `internals.html`, `roadmap.html`, `404.html`).
- Loaded external Google Fonts (`Bricolage Grotesque`, `IBM Plex Sans`, `JetBrains Mono`) instead of zero-latency system fonts.
- Dark theme only; no light theme toggle or `prefers-color-scheme` support.
- Missing `website/data.json` single source of truth for version, tarballs, and examples.
- Missing global client-side search across documentation pages.
- Missing full 17-file `examples/` gallery, full EBNF grammar, complete `E0001`–`E2035` reference table, Book landing page, and Compiler Internals page.
- Missing SEO assets (`og-image.png`, `sitemap.xml`, `robots.txt`, JSON-LD `SoftwareSourceCode`, canonical URLs), favicon PNG set, `.github/workflows/pages.yml`, `website/CNAME`, and `website/README.md`.

---

## 2. Task Completion Matrix

| Task | Status | Notes & Evidence |
| :--- | :--- | :--- |
| Static site (`website/`, plain HTML/CSS/JS) | **DONE** | Zero frameworks, zero external font/CDN requests; deploys directly on GitHub Pages. |
| Git workflow (`website/redesign`, unpushed) | **DONE** | Committed on `website/redesign`; not pushed. |
| Real verified examples from `examples/` | **DONE** | All 16 standalone `.ipar` files + `helpers/banner.ipar` verified with `./bin/iparc run`. |
| Accurate `v0.1.0-alpha` feature claims | **DONE** | Truthfully reflects shipped `v0.1.0-alpha` features (`[T]`/`[T; N]` arrays, `struct`, `import`, `stdlib/`, `fmt`, `repl`) and clearly notes experimental integer-only `--backend arm64`. |
| All 9 pages built | **DONE** | `index.html`, `get-started.html`, `tour.html`, `reference.html`, `examples.html`, `book.html`, `internals.html`, `roadmap.html`, `404.html`. |
| `.ipar` syntax highlighter (`tmLanguage` parity) | **DONE** | `website/assets/site.js` mirrors `editors/vscode/syntaxes/ipar.tmLanguage.json`. |
| Copy buttons & dark/light theme toggle | **DONE** | Keyboard-accessible Copy buttons on code/install blocks; `data-theme` respects `prefers-color-scheme` and `localStorage` with `try/catch`. |
| Client-side docs search (`/` shortcut) | **DONE** | Modal search across pages, CLI commands, error codes, and all 17 examples. |
| "Try it" sample output + placeholder | **DONE** | Clearly labeled pre-recorded sample output switcher + explicit placeholder for future WASM/sandbox playground. |
| `website/data.json` single source of truth | **DONE** | Stores version, tag, repo URL, release tarballs, install commands, 17 examples, and search index. |
| Accessibility & Responsive (`>= 360px`) | **DONE** | Skip link, semantic landmarks, single `<h1>` per page, AA contrast in both themes, `prefers-reduced-motion`, Lighthouse Accessibility **100/100**. |
| Performance (`< 300 KB` home weight) | **DONE** | Home uncompressed bundle (`index.html` + `styles.css` + `site.js` + `data.json` + `favicon.svg`) = **53,925 bytes (~52.7 KB)**; Lighthouse Performance **100/100**. |
| SEO & Social Assets | **DONE** | Unique titles/descriptions, canonical links, OG/Twitter tags, `og-image.png` (`1200x630`), `favicon.svg`/`favicon-32.png`/`apple-touch-icon.png`, `sitemap.xml`, `robots.txt`, JSON-LD `SoftwareSourceCode`; Lighthouse SEO **100/100**. |
| Link audit (internal + external) | **PARTIAL** | 0 broken internal links across all 9 pages. 10 GitHub/MIT URLs returned HTTP `200`; `https://iparayush.github.io/IPAR/*` canonical/sitemap URLs will resolve after GitHub Pages is enabled; `https://www.npmjs.com/package/ipar-lang` (in `README`/npm links, not HTML anchors) blocks automated `HEAD` with `403`. |
| GitHub Pages deploy workflow + `CNAME` + `website/README.md` | **DONE** | Added `.github/workflows/pages.yml`, `website/CNAME` placeholder, and `website/README.md`. |

---

## 3. Verification Results

### Lighthouse Scores (`http://127.0.0.1:8766/`)
- **Performance:** `100`
- **Accessibility:** `100`
- **Best Practices:** `100`
- **SEO:** `100`

### Local HTTP Verification (`python3 -m http.server 8766 -d website`)
All pages and assets returned HTTP `200`:
- `index.html`, `get-started.html`, `tour.html`, `reference.html`, `examples.html`, `book.html`, `internals.html`, `roadmap.html`, `404.html`
- `data.json`, `sitemap.xml`, `robots.txt`, `assets/styles.css`, `assets/site.js`, `assets/favicon.svg`, `assets/og-image.png`
- Headless Chrome `--dump-dom` verified `examples.html` rendered all `17` example cards from `data.json`.

---

## 4. Manual Checklist (Post-Merge)

1. **Merge & Push:** Review `git diff main..website/redesign`, merge to `main`, and push (`git push origin main`).
2. **Enable GitHub Pages:** In GitHub **Repository Settings → Pages**, set **Source** to **GitHub Actions** so `.github/workflows/pages.yml` publishes `website/`.
3. **Custom Domain (Optional):**
   - Replace the comment placeholder in `website/CNAME` with your domain (e.g. `ipar-lang.org`).
   - Add DNS `A` records (`185.199.108.153`–`185.199.111.153`) or `CNAME` (`iparayush.github.io`) at your registrar.
   - Replace `https://iparayush.github.io/IPAR` across `website/*.html`, `website/data.json`, `website/sitemap.xml`, and `website/robots.txt` with your custom domain, then enable **Enforce HTTPS**.
4. **Homebrew Formula SHA256:** Replace `REPLACE_WITH_SOURCE_TARBALL_SHA256` in `packaging/homebrew/ipar.rb` if publishing a Homebrew tap.
