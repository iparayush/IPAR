# IPAR Official Website (`website/`)

Static multi-page documentation and showcase site for the IPAR programming language (`v0.1.0-alpha`), built with plain HTML5, CSS3, and zero-dependency vanilla JavaScript for instant GitHub Pages deployment.

## Preview Locally

Run a local static HTTP server from `website/`:

```bash
python3 -m http.server 8765 -d website
```

Then open [http://localhost:8765/](http://localhost:8765/).

> Avoid opening HTML files directly with `file://` when testing `data.json` hydration (browsers block `fetch("data.json")` on `file://` URLs; `python3 -m http.server` serves `data.json` over HTTP).

## Structure

- `data.json` — Single source of truth for version, release URLs, install commands, verified examples, and global search index entries.
- `assets/styles.css` — Shared responsive design system (dark & light theme tokens, syntax highlighting colors, accessible skip/focus rules).
- `assets/site.js` — `.ipar` syntax highlighter (matching `editors/vscode/syntaxes/ipar.tmLanguage.json`), clipboard copy buttons, theme toggle, search modal (`/`), and `data.json` hydration.
- `assets/` — SVG/PNG favicons (`favicon.svg`, `favicon-32.png`, `apple-touch-icon.png`) and social preview (`og-image.svg`, `og-image.png`).
- Pages: `index.html`, `get-started.html`, `tour.html`, `reference.html`, `examples.html`, `book.html`, `internals.html`, `roadmap.html`, `404.html`.
- SEO & Deploy: `sitemap.xml`, `robots.txt`, `CNAME`, and `.github/workflows/pages.yml`.

## How to Update Version or Download URLs

Edit `website/data.json`:

```json
{
  "version": "0.1.0-alpha",
  "releaseTag": "v0.1.0-alpha",
  ...
}
```

Also update static fallback `<span data-site-version>` text and canonical/OG metadata if bumping major milestones.

## How to Add a New Page

1. Copy an existing documentation page (e.g., `book.html`) to `website/<slug>.html`.
2. Update `<title>`, `<meta name="description">`, `<link rel="canonical">`, Open Graph / Twitter tags, and the single `<h1>`.
3. Add the link to `<nav id="site-nav">` across pages and set `aria-current="page"` on the active item.
4. Add a search entry in `website/data.json` under `"searchIndex"` and add the `<url>` to `website/sitemap.xml`.

## How to Edit or Add Examples

Verify every example with `./bin/iparc run examples/<file>.ipar`, then update its `"code"` and `"output"` fields inside `website/data.json` under `"examples"`.

## Custom Domain Setup (`CNAME`)

1. Replace the placeholder comments in `website/CNAME` with your single domain name (for example `ipar-lang.org`).
2. Add DNS records at your registrar (`A` records to GitHub Pages IPs `185.199.108.153`–`185.199.111.153` for apex domains, or a `CNAME` to `iparayush.github.io` for subdomains).
3. In GitHub **Settings -> Pages**, verify the custom domain and enable **Enforce HTTPS**.
