"use client";

import { useState } from "react";
import Link from "next/link";
import { ChevronLeft, ChevronRight, Menu, BookOpen } from "lucide-react";
import { DOC_SECTIONS } from "@/data/ipar";
import { CodeBlock } from "@/components/CodeBlock";

export default function DocsPage() {
  const [activeIdx, setActiveIdx] = useState(0);
  const [sidebarOpen, setSidebarOpen] = useState(false);

  const current = DOC_SECTIONS[activeIdx];
  const prev = activeIdx > 0 ? DOC_SECTIONS[activeIdx - 1] : null;
  const next = activeIdx < DOC_SECTIONS.length - 1 ? DOC_SECTIONS[activeIdx + 1] : null;

  return (
    <div className="mx-auto max-w-[1380px] px-4 sm:px-6 lg:px-8 py-10">
      <div className="flex items-center justify-between lg:hidden mb-6">
        <h1 className="text-2xl font-bold text-[#F8FAFC]">Documentation</h1>
        <button
          type="button"
          onClick={() => setSidebarOpen((v) => !v)}
          className="inline-flex items-center gap-2 rounded-lg border border-[rgba(89,197,255,0.35)] bg-[#0B1427] px-3 py-2 text-xs font-mono text-[#F8FAFC]"
        >
          <Menu className="w-4 h-4 text-[#00D9FF]" />
          <span>Topics</span>
        </button>
      </div>

      <div className="grid grid-cols-1 gap-8 lg:grid-cols-[260px_minmax(0,1fr)_220px]">
        {/* Left Sidebar */}
        <aside
          className={`${
            sidebarOpen ? "block" : "hidden"
          } lg:block glass-card rounded-2xl p-4 h-fit lg:sticky lg:top-20`}
          aria-label="Documentation navigation"
        >
          <div className="flex items-center justify-between mb-3 px-2">
            <span className="font-mono text-xs uppercase tracking-wider text-[#00D9FF]">
              Manual
            </span>
            <Link href="/docs/spec" className="font-mono text-[11px] text-[#FFD84D] hover:underline">
              MDX Spec
            </Link>
          </div>
          <nav className="space-y-1">
            {DOC_SECTIONS.map((sec, idx) => (
              <a
                key={sec.slug}
                href={`#${sec.slug}`}
                onClick={() => {
                  setActiveIdx(idx);
                  setSidebarOpen(false);
                }}
                className={`block rounded-lg px-3 py-2 text-sm transition ${
                  idx === activeIdx
                    ? "bg-[#14243A] text-[#00D9FF] font-medium border border-[rgba(0,217,255,0.35)]"
                    : "text-[#A5B2C5] hover:bg-[#0B1427] hover:text-[#F8FAFC]"
                }`}
              >
                {sec.title}
              </a>
            ))}
          </nav>
        </aside>

        {/* Main Content */}
        <article className="min-w-0 space-y-12">
          <header className="border-b border-[rgba(89,197,255,0.2)] pb-6">
            <p className="font-mono text-xs uppercase tracking-widest text-[#00D9FF] mb-2">
              IPAR v0.1.0-alpha Documentation
            </p>
            <h1 className="text-3xl sm:text-4xl font-bold text-[#F8FAFC] mb-2">
              {current.title}
            </h1>
            <p className="text-[#A5B2C5] text-base">{current.summary}</p>
          </header>

          <div className="space-y-10">
            {DOC_SECTIONS.map((sec, idx) => (
              <section
                key={sec.slug}
                id={sec.slug}
                onMouseEnter={() => setActiveIdx(idx)}
                className="scroll-mt-24 rounded-2xl border border-[rgba(89,197,255,0.18)] bg-[#0B1427]/60 p-6 space-y-4"
              >
                <div className="flex items-center justify-between gap-2">
                  <h2 className="text-xl font-bold text-[#F8FAFC]">{sec.title}</h2>
                  <span className="font-mono text-xs text-[#64748B]">#{sec.slug}</span>
                </div>
                {sec.content.map((para, pIdx) => (
                  <p key={pIdx} className="text-sm sm:text-base text-[#A5B2C5] leading-relaxed">
                    {para}
                  </p>
                ))}
                {sec.code && (
                  <CodeBlock
                    filename={`${sec.slug}.${sec.output ? "ipar" : "sh"}`}
                    language={sec.output ? "ipar" : "bash"}
                    code={sec.code}
                    output={sec.output}
                    commandPrompt={sec.output ? `$ iparc run ${sec.slug}.ipar` : undefined}
                  />
                )}
              </section>
            ))}
          </div>

          {/* Prev / Next Navigation */}
          <div className="flex flex-col sm:flex-row justify-between gap-4 border-t border-[rgba(89,197,255,0.2)] pt-6">
            {prev ? (
              <a
                href={`#${prev.slug}`}
                onClick={() => setActiveIdx(activeIdx - 1)}
                className="glass-card rounded-xl px-4 py-3 flex items-center gap-2 text-sm text-[#F8FAFC]"
              >
                <ChevronLeft className="w-4 h-4 text-[#00D9FF]" />
                <span>Previous: {prev.title}</span>
              </a>
            ) : (
              <span />
            )}
            {next && (
              <a
                href={`#${next.slug}`}
                onClick={() => setActiveIdx(activeIdx + 1)}
                className="glass-card rounded-xl px-4 py-3 flex items-center gap-2 text-sm text-[#F8FAFC]"
              >
                <span>Next: {next.title}</span>
                <ChevronRight className="w-4 h-4 text-[#00D9FF]" />
              </a>
            )}
          </div>
        </article>

        {/* Right Table of Contents */}
        <aside className="hidden xl:block glass-card rounded-2xl p-4 h-fit sticky top-20">
          <div className="flex items-center gap-2 font-mono text-xs uppercase tracking-wider text-[#FFD84D] mb-3">
            <BookOpen className="w-3.5 h-3.5" />
            <span>On This Page</span>
          </div>
          <ul className="space-y-1.5 text-xs text-[#A5B2C5]">
            {DOC_SECTIONS.slice(0, 10).map((sec, idx) => (
              <li key={sec.slug}>
                <a
                  href={`#${sec.slug}`}
                  onClick={() => setActiveIdx(idx)}
                  className="hover:text-[#00D9FF] transition block py-0.5"
                >
                  {sec.title}
                </a>
              </li>
            ))}
          </ul>
        </aside>
      </div>
    </div>
  );
}
