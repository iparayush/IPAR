(function () {
  "use strict";

  const THEME_KEY = "ipar-theme";

  function safeGetStorage(key) {
    try {
      return window.localStorage.getItem(key);
    } catch {
      return null;
    }
  }

  function safeSetStorage(key, val) {
    try {
      window.localStorage.setItem(key, val);
    } catch {
      // Ignore storage errors in restricted contexts
    }
  }

  function resolveInitialTheme() {
    try {
      const q = new URLSearchParams(window.location.search).get("theme");
      if (q === "light" || q === "dark") return q;
    } catch {
      // Ignore URLSearchParams errors
    }
    const saved = safeGetStorage(THEME_KEY);
    if (saved === "light" || saved === "dark") return saved;
    if (window.matchMedia && window.matchMedia("(prefers-color-scheme: light)").matches) {
      return "light";
    }
    return "dark";
  }

  function applyTheme(theme) {
    document.documentElement.setAttribute("data-theme", theme);
    document.querySelectorAll("[data-theme-toggle]").forEach((btn) => {
      btn.setAttribute("aria-pressed", String(theme === "light"));
      btn.textContent = theme === "light" ? "Theme: Light" : "Theme: Dark";
    });
  }

  function escapeHtml(text) {
    return String(text)
      .replace(/&/g, "&amp;")
      .replace(/</g, "&lt;")
      .replace(/>/g, "&gt;");
  }

  // Single-pass tokenizer mirroring editors/vscode/syntaxes/ipar.tmLanguage.json.
  // Preserves every character cleanly without re-scanning generated HTML spans.
  const CONTROL_KW = new Set(["if", "else", "while", "for", "in", "return", "break", "continue"]);
  const DECL_KW = new Set(["fn", "let", "const", "struct", "import"]);
  const TYPES = new Set(["int", "float", "bool", "string", "char", "void"]);
  const BOOLS = new Set(["true", "false"]);
  const BUILTINS = new Set([
    "print", "println", "Show", "input", "len", "push", "substring",
    "to_string", "parse_int", "panic", "assert", "read_file", "write_file",
    "file_exists", "ipar_exit"
  ]);

  const TOKEN_RE = /(\/\*[\s\S]*?\*\/|\/\/[^\n]*|"(?:\\[\s\S]|[^"\\])*"|'(?:\\[\s\S]|[^'\\])*'|\b[0-9]+\.[0-9]+\b|\b[0-9]+\b|\b[a-zA-Z_][a-zA-Z0-9_]*\b|->|\.\.|\+\+|--|\+=|-=|\*=|\/=|%=|==|!=|<=|>=|&&|\|\||[+\-*/%=<>!(){}\[\]:;,.])/g;

  function highlightIpar(raw) {
    const source = String(raw);
    let out = "";
    let lastIndex = 0;
    TOKEN_RE.lastIndex = 0;

    let m;
    while ((m = TOKEN_RE.exec(source)) !== null) {
      if (m.index > lastIndex) {
        out += escapeHtml(source.slice(lastIndex, m.index));
      }
      const tok = m[0];
      const escaped = escapeHtml(tok);

      if (tok.startsWith("//") || tok.startsWith("/*")) {
        out += `<span class="tok-com">${escaped}</span>`;
      } else if (tok.startsWith('"') || tok.startsWith("'")) {
        out += `<span class="tok-str">${escaped}</span>`;
      } else if (/^[0-9]/.test(tok)) {
        out += `<span class="tok-num">${escaped}</span>`;
      } else if (/^[a-zA-Z_]/.test(tok)) {
        if (CONTROL_KW.has(tok)) {
          out += `<span class="tok-kw">${escaped}</span>`;
        } else if (DECL_KW.has(tok)) {
          out += `<span class="tok-decl">${escaped}</span>`;
        } else if (TYPES.has(tok)) {
          out += `<span class="tok-type">${escaped}</span>`;
        } else if (BOOLS.has(tok)) {
          out += `<span class="tok-bool">${escaped}</span>`;
        } else if (BUILTINS.has(tok)) {
          out += `<span class="tok-builtin">${escaped}</span>`;
        } else {
          const rest = source.slice(TOKEN_RE.lastIndex);
          if (/^\s*\(/.test(rest)) {
            out += `<span class="tok-fn">${escaped}</span>`;
          } else {
            out += escaped;
          }
        }
      } else {
        out += `<span class="tok-op">${escaped}</span>`;
      }
      lastIndex = TOKEN_RE.lastIndex;
    }

    if (lastIndex < source.length) {
      out += escapeHtml(source.slice(lastIndex));
    }
    return out;
  }

  window.iparHighlight = highlightIpar;

  function renderHighlightedLines(raw) {
    const lines = String(raw).split("\n");
    if (lines.length <= 1) return highlightIpar(raw);
    return lines
      .map((line, i) => {
        const html = highlightIpar(line);
        return `<span class="code-line"><span class="code-ln" aria-hidden="true">${i + 1}</span><span>${html || " "}</span></span>`;
      })
      .join("");
  }

  function decorateCodeHead(head) {
    if (!head || head.dataset.decorated) return;
    const first = head.firstElementChild;
    if (first && !head.querySelector(".term-dots")) {
      const wrap = document.createElement("span");
      wrap.className = "code-title-wrap";
      const dots = document.createElement("span");
      dots.className = "term-dots";
      dots.setAttribute("aria-hidden", "true");
      dots.innerHTML = "<span></span><span></span><span></span>";
      first.classList.add("code-tab-name");
      head.insertBefore(wrap, first);
      wrap.appendChild(dots);
      wrap.appendChild(first);
    }
    head.dataset.decorated = "1";
  }

  function highlightAllCodeBlocks() {
    document.querySelectorAll(".code-head").forEach(decorateCodeHead);
    document.querySelectorAll("code.language-ipar").forEach((el) => {
      if (!el.dataset.highlighted) {
        const raw = el.textContent;
        const pre = el.closest("pre");
        if (pre) {
          pre.dataset.rawCode = raw;
          if (raw.includes("\n")) pre.classList.add("has-line-numbers");
        }
        el.innerHTML = renderHighlightedLines(raw);
        el.dataset.highlighted = "1";
      }
    });
  }

  async function copyToClipboard(text, btn) {
    try {
      await navigator.clipboard.writeText(text);
      const old = btn.textContent;
      btn.textContent = "Copied";
      btn.classList.add("copied");
      setTimeout(() => {
        btn.textContent = old;
        btn.classList.remove("copied");
      }, 1500);
    } catch {
      btn.textContent = "Copy failed";
    }
  }

  function wireCopyButtons() {
    document.addEventListener("click", (e) => {
      const btn = e.target.closest(".copy-btn");
      if (!btn) return;
      if (btn.dataset.copyText) {
        copyToClipboard(btn.dataset.copyText, btn);
        return;
      }
      if (btn.dataset.copyTarget) {
        const target = document.getElementById(btn.dataset.copyTarget);
        if (target) copyToClipboard(target.dataset.rawCode || target.textContent, btn);
        return;
      }
      const box = btn.closest(".code-box");
      if (box) {
        const pre = box.querySelector(".code-body");
        if (pre) copyToClipboard(pre.dataset.rawCode || pre.textContent, btn);
      }
    });
  }

  function initThemeAndNav() {
    applyTheme(resolveInitialTheme());
    document.querySelectorAll("[data-theme-toggle]").forEach((toggle) => {
      toggle.addEventListener("click", () => {
        const next = document.documentElement.getAttribute("data-theme") === "light" ? "dark" : "light";
        safeSetStorage(THEME_KEY, next);
        applyTheme(next);
      });
    });

    const header = document.querySelector(".site-header");
    if (header) {
      const onScroll = () => header.classList.toggle("is-scrolled", window.scrollY > 8);
      window.addEventListener("scroll", onScroll, { passive: true });
      onScroll();
    }

    const moreBtn = document.querySelector(".nav-more-btn");
    const moreMenu = document.querySelector(".nav-more-menu");
    if (moreBtn && moreMenu) {
      moreBtn.addEventListener("click", (e) => {
        e.stopPropagation();
        const open = moreMenu.hidden;
        moreMenu.hidden = !open;
        moreBtn.setAttribute("aria-expanded", String(open));
      });
      document.addEventListener("click", (e) => {
        if (!moreMenu.hidden && !e.target.closest(".nav-more")) {
          moreMenu.hidden = true;
          moreBtn.setAttribute("aria-expanded", "false");
        }
      });
      document.addEventListener("keydown", (e) => {
        if (e.key === "Escape" && !moreMenu.hidden) {
          moreMenu.hidden = true;
          moreBtn.setAttribute("aria-expanded", "false");
          moreBtn.focus();
        }
      });
    }

    const menuBtn = document.getElementById("menu-toggle");
    const nav = document.getElementById("site-nav");
    if (menuBtn && nav) {
      menuBtn.addEventListener("click", () => {
        const open = nav.classList.toggle("open");
        menuBtn.setAttribute("aria-expanded", String(open));
      });
      nav.querySelectorAll("a").forEach((a) => {
        a.addEventListener("click", () => {
          nav.classList.remove("open");
          menuBtn.setAttribute("aria-expanded", "false");
        });
      });
    }
  }

  function initSearchModal(data) {
    const backdrop = document.getElementById("search-modal");
    const openBtns = document.querySelectorAll("[data-search-open], #search-open");
    const closeBtn = document.getElementById("search-close");
    const input = document.getElementById("search-input");
    const results = document.getElementById("search-results");
    if (!backdrop || !openBtns.length || !input || !results) return;

    const entries = [
      ...(data.searchIndex || []),
      ...(data.examples || []).map((ex) => ({
        title: `${ex.file} — ${ex.title}`,
        url: `examples.html#${ex.id}`,
        section: "Example",
        text: `${ex.category} ${ex.code}`
      }))
    ];

    function render(query) {
      const q = query.trim().toLowerCase();
      const hits = q
        ? entries.filter((item) =>
            `${item.title} ${item.section} ${item.text}`.toLowerCase().includes(q)
          )
        : (data.searchIndex || []).slice(0, 8);

      if (!hits.length) {
        results.innerHTML = `<div class="search-hit"><strong>No matches for "${escapeHtml(q)}"</strong><small>Try factorial, LLVM, E2014, struct, or emit-llvm.</small></div>`;
        return;
      }

      results.innerHTML = hits
        .slice(0, 12)
        .map(
          (h) => `
          <a class="search-hit" href="${escapeHtml(h.url)}">
            <strong>${escapeHtml(h.title)}</strong>
            <small>${escapeHtml(h.section)} — ${escapeHtml(h.text.slice(0, 110))}</small>
          </a>`
        )
        .join("");
    }

    let lastOpener = null;
    function openModal(opener) {
      lastOpener = opener || openBtns[0];
      backdrop.hidden = false;
      render(input.value);
      setTimeout(() => input.focus(), 10);
    }

    function closeModal() {
      backdrop.hidden = true;
      if (lastOpener) lastOpener.focus();
    }

    openBtns.forEach((btn) => btn.addEventListener("click", () => openModal(btn)));
    if (closeBtn) closeBtn.addEventListener("click", closeModal);
    backdrop.addEventListener("click", (e) => {
      if (e.target === backdrop) closeModal();
    });
    input.addEventListener("input", () => render(input.value));

    document.addEventListener("keydown", (e) => {
      if (
        e.key === "/" &&
        backdrop.hidden &&
        !["INPUT", "TEXTAREA", "SELECT"].includes(document.activeElement.tagName)
      ) {
        e.preventDefault();
        openModal();
      } else if (e.key === "Escape" && !backdrop.hidden) {
        closeModal();
      }
    });
  }

  function hydrateInstallTabs(data) {
    const codeEl = document.getElementById("install-cmd");
    const tabBtns = document.querySelectorAll("[data-install-tab]");
    if (!codeEl || !tabBtns.length || !data.installCommands) return;

    const selectTab = (key) => {
      if (!data.installCommands[key]) return;
      codeEl.textContent = data.installCommands[key];
      tabBtns.forEach((btn) => {
        btn.setAttribute("aria-selected", String(btn.dataset.installTab === key));
      });
    };

    tabBtns.forEach((btn) => {
      btn.addEventListener("click", () => selectTab(btn.dataset.installTab));
    });
    selectTab(tabBtns[0].dataset.installTab);
  }

  function hydrateTryIt(data) {
    const select = document.getElementById("try-select");
    const codeEl = document.getElementById("try-code");
    const outEl = document.getElementById("try-output");
    const fileEl = document.getElementById("try-filename");
    if (!select || !codeEl || !outEl || !data.examples) return;

    const subset = data.examples.filter((e) => !e.isHelper).slice(0, 6);
    select.innerHTML = subset
      .map((ex) => `<option value="${escapeHtml(ex.id)}">${escapeHtml(ex.file)} — ${escapeHtml(ex.title)}</option>`)
      .join("");

    const render = (id) => {
      const ex = subset.find((item) => item.id === id) || subset[0];
      if (!ex) return;
      if (fileEl) fileEl.textContent = ex.file;
      codeEl.dataset.rawCode = ex.code;
      codeEl.classList.toggle("has-line-numbers", ex.code.includes("\n"));
      codeEl.innerHTML = renderHighlightedLines(ex.code);
      const promptEl = document.getElementById("try-prompt");
      if (promptEl) promptEl.textContent = `$ iparc run ${ex.file}`;
      outEl.textContent = ex.output;
    };

    select.addEventListener("change", () => render(select.value));
    render(subset[0].id);
  }

  function hydrateExamplesGallery(data) {
    const grid = document.getElementById("examples-gallery");
    const filterInput = document.getElementById("examples-filter");
    if (!grid || !data.examples) return;

    const render = (q) => {
      const term = (q || "").trim().toLowerCase();
      const list = data.examples.filter((ex) =>
        !term || `${ex.file} ${ex.title} ${ex.category} ${ex.code}`.toLowerCase().includes(term)
      );

      grid.innerHTML = list
        .map(
          (ex) => `
          <article class="code-box" id="${escapeHtml(ex.id)}">
            <div class="code-head">
              <span>${escapeHtml(ex.file)} &middot; ${escapeHtml(ex.title)}</span>
              <div style="display:flex;gap:0.4rem;align-items:center;">
                <a class="copy-btn" href="${escapeHtml(data.repoUrl)}/blob/main/${escapeHtml(ex.file)}" target="_blank" rel="noreferrer">View on GitHub</a>
                <button type="button" class="copy-btn">Copy</button>
              </div>
            </div>
            <pre class="code-body ${ex.code.includes("\n") ? "has-line-numbers" : ""}" data-raw-code="${escapeHtml(ex.code)}"><code class="language-ipar">${renderHighlightedLines(ex.code)}</code></pre>
            <div class="output-panel">
              <div class="output-label"><span class="output-prompt">$ iparc run ${escapeHtml(ex.file)}</span><span class="output-meta"><span>sample output</span><span>exit 0</span></span></div>
              <pre class="output-pre">${escapeHtml(ex.output)}</pre>
            </div>
          </article>`
        )
        .join("");
      grid.querySelectorAll(".code-head").forEach(decorateCodeHead);
    };

    if (filterInput) {
      filterInput.addEventListener("input", () => render(filterInput.value));
    }
    render("");
  }

  async function init() {
    initThemeAndNav();
    wireCopyButtons();
    highlightAllCodeBlocks();

    let data = {
      version: "0.1.0-alpha",
      releaseTag: "v0.1.0-alpha",
      repoUrl: "https://github.com/iparayush/IPAR",
      installCommands: {},
      examples: [],
      searchIndex: []
    };

    try {
      const res = await fetch("data.json");
      if (res.ok) data = await res.json();
    } catch {
      // Graceful fallback when previewed via file://
    }

    document.querySelectorAll("[data-site-version]").forEach((el) => {
      el.textContent = data.version;
    });
    document.querySelectorAll("[data-release-tag]").forEach((el) => {
      el.textContent = data.releaseTag;
    });

    hydrateInstallTabs(data);
    hydrateTryIt(data);
    hydrateExamplesGallery(data);
    initSearchModal(data);
  }

  document.addEventListener("DOMContentLoaded", init);
})();
