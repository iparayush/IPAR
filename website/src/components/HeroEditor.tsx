"use client";

import { useState } from "react";
import { motion, useReducedMotion } from "framer-motion";
import { Folder, FileCode2, Search, Settings, Terminal as TerminalIcon, Copy, Check } from "lucide-react";
import { tokenizeIpar, TOKEN_CLASSES } from "@/lib/highlight";

const EXPLORER_FILES = [
  {
    name: "hello.ipar",
    folder: "examples",
    code: `fn main() {\n    Show("Hello, IPAR!");\n}`,
    cmd: "iparc build hello.ipar -o hello",
    run: "./hello",
    out: "Hello, IPAR!"
  },
  {
    name: "math.ipar",
    folder: "examples",
    code: `fn factorial(n: int) -> int {\n    if n <= 1 { return 1; }\n    return n * factorial(n - 1);\n}\n\nfn main() {\n    println(factorial(5));\n}`,
    cmd: "iparc run examples/math.ipar",
    run: "",
    out: "120"
  },
  {
    name: "primes.ipar",
    folder: "examples",
    code: `fn is_prime(n: int) -> bool {\n    if n < 2 { return false; }\n    let d = 2;\n    while d * d <= n {\n        if n % d == 0 { return false; }\n        d++;\n    }\n    return true;\n}`,
    cmd: "iparc check examples/primes.ipar",
    run: "",
    out: "Semantic check passed (0 errors)"
  }
];

export function HeroEditor() {
  const prefersReduced = useReducedMotion();
  const [activeIdx, setActiveIdx] = useState(0);
  const [copied, setCopied] = useState(false);

  const file = EXPLORER_FILES[activeIdx];
  const lines = file.code.split("\n");

  const handleCopy = async () => {
    try {
      await navigator.clipboard.writeText(file.code);
      setCopied(true);
      setTimeout(() => setCopied(false), 1500);
    } catch {
      // Ignore clipboard failure
    }
  };

  return (
    <div className="relative">
      {/* Soft cyan backlight halo */}
      <div
        className="pointer-events-none absolute -inset-4 rounded-3xl opacity-45 blur-2xl"
        style={{ background: "radial-gradient(circle at 55% 45%, rgba(0,217,255,0.28), transparent 70%)" }}
        aria-hidden="true"
      />

      <motion.div
        animate={prefersReduced ? undefined : { y: [0, -6, 0] }}
        transition={{ duration: 6, repeat: Infinity, ease: "easeInOut" }}
        className="editor-glow relative rounded-2xl bg-[#070D1B]/95 backdrop-blur-xl overflow-hidden"
      >
        {/* Title Bar */}
        <div className="flex items-center justify-between border-b border-[rgba(89,197,255,0.22)] bg-[#0B1427]/95 px-4 py-2.5">
          <div className="flex items-center gap-3">
            <div className="flex items-center gap-1.5" aria-hidden="true">
              <span className="h-2.5 w-2.5 rounded-full border border-[#59C5FF]/40 bg-[#14243A]" />
              <span className="h-2.5 w-2.5 rounded-full border border-[#59C5FF]/40 bg-[#14243A]" />
              <span className="h-2.5 w-2.5 rounded-full border border-[#59C5FF]/40 bg-[#14243A]" />
            </div>
            <div className="flex items-center gap-1.5 rounded-md border border-[rgba(89,197,255,0.3)] bg-[#14243A]/85 px-2.5 py-0.5 text-xs font-mono text-[#F8FAFC]">
              <FileCode2 className="w-3.5 h-3.5 text-[#00D9FF]" />
              <span>{file.name}</span>
            </div>
          </div>

          <div className="flex items-center gap-2 text-[#A5B2C5]">
            <div className="hidden sm:flex items-center gap-1.5 rounded border border-[rgba(89,197,255,0.2)] bg-[#070D1B]/70 px-2.5 py-1 text-[11px] font-mono">
              <Search className="w-3 h-3 text-[#20BCEB]" />
              <span>Search symbols</span>
            </div>
            <button
              type="button"
              onClick={handleCopy}
              className="inline-flex items-center gap-1 rounded border border-[rgba(89,197,255,0.25)] bg-[#14243A]/70 px-2 py-1 text-[11px] font-mono text-[#F8FAFC] hover:border-[#00D9FF]"
              aria-label="Copy sample code"
            >
              {copied ? <Check className="w-3 h-3 text-[#7EE787]" /> : <Copy className="w-3 h-3" />}
              <span>{copied ? "Copied" : "Copy"}</span>
            </button>
            <Settings className="w-3.5 h-3.5 hidden sm:block opacity-70" aria-hidden="true" />
          </div>
        </div>

        {/* Main Editor Grid */}
        <div className="grid grid-cols-1 sm:grid-cols-[170px_minmax(0,1fr)]">
          {/* File Explorer Sidebar */}
          <div className="hidden sm:flex flex-col justify-between border-r border-[rgba(89,197,255,0.18)] bg-[#081022]/90 p-3 text-xs font-mono">
            <div className="space-y-1.5">
              <div className="flex items-center gap-1.5 text-[11px] uppercase tracking-wider text-[#A5B2C5] px-1 mb-2">
                <Folder className="w-3.5 h-3.5 text-[#20BCEB]" />
                <span>examples</span>
              </div>
              {EXPLORER_FILES.map((item, idx) => (
                <button
                  key={item.name}
                  type="button"
                  onClick={() => setActiveIdx(idx)}
                  className={`flex w-full items-center gap-2 rounded px-2 py-1.5 text-left transition ${
                    idx === activeIdx
                      ? "bg-[#14243A] text-[#00D9FF] border border-[rgba(0,217,255,0.35)]"
                      : "text-[#A5B2C5] hover:bg-[#0E1A30] hover:text-[#F8FAFC]"
                  }`}
                >
                  <FileCode2 className="w-3.5 h-3.5 shrink-0" />
                  <span className="truncate">{item.name}</span>
                </button>
              ))}
            </div>
            <div className="border-t border-[rgba(89,197,255,0.12)] pt-2 text-[10px] text-[#64748B]">
              LLVM &middot; ARM64
            </div>
          </div>

          {/* Code + Terminal Stack */}
          <div className="flex flex-col min-w-0">
            <div className="flex justify-between p-4 min-h-[168px] bg-[#070D1B]/80">
              <pre className="font-mono text-[13px] leading-6 overflow-x-auto w-full">
                <code>
                  {lines.map((line, i) => (
                    <span key={i} className="grid grid-cols-[1.5rem_minmax(0,1fr)] gap-3">
                      <span className="select-none text-right text-[#475569]">{i + 1}</span>
                      <span>
                        {tokenizeIpar(line).map((tok, j) => (
                          <span key={j} className={TOKEN_CLASSES[tok.type]}>
                            {tok.text}
                          </span>
                        ))}
                      </span>
                    </span>
                  ))}
                </code>
              </pre>

              {/* Subtle Editor Minimap Bar */}
              <div className="hidden md:flex flex-col gap-1.5 pl-4 border-l border-[rgba(89,197,255,0.1)] opacity-45 w-14 shrink-0" aria-hidden="true">
                <div className="h-1.5 w-9 rounded bg-[#20BCEB]" />
                <div className="h-1.5 w-11 rounded bg-[#FFD84D]/80" />
                <div className="h-1.5 w-6 rounded bg-[#A5B2C5]" />
                <div className="h-6 w-11 rounded bg-[#14243A] mt-2 border border-[#20BCEB]/30" />
              </div>
            </div>

            {/* Integrated Terminal Panel */}
            <div className="border-t border-[rgba(89,197,255,0.22)] bg-[#040812] p-4 font-mono text-xs">
              <div className="flex items-center justify-between text-[#A5B2C5] mb-2">
                <span className="inline-flex items-center gap-1.5 text-[#F8FAFC]">
                  <TerminalIcon className="w-3.5 h-3.5 text-[#00D9FF]" />
                  <span>Terminal</span>
                </span>
                <span className="text-[11px] text-[#00D9FF]/75">iparc v0.1.0-alpha</span>
              </div>
              <div className="space-y-1">
                <div className="text-[#F8FAFC]">
                  <span className="text-[#00D9FF]">$</span> {file.cmd}
                </div>
                {file.run && (
                  <div className="text-[#F8FAFC]">
                    <span className="text-[#00D9FF]">$</span> {file.run}
                  </div>
                )}
                <div className="text-[#7EE787] pt-0.5">{file.out}</div>
              </div>
            </div>
          </div>
        </div>
      </motion.div>
    </div>
  );
}
