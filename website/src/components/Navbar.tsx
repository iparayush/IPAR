"use client";

import { useState } from "react";
import Link from "next/link";
import { usePathname } from "next/navigation";
import { Menu, X } from "lucide-react";
import { Logo } from "./Logo";
import { PROJECT_INFO } from "@/data/ipar";

const NAV_ITEMS = [
  { label: "Home", href: "/" },
  { label: "Learn", href: "/#learn" },
  { label: "Documentation", href: "/docs" },
  { label: "Playground", href: "/playground" },
  { label: "Download", href: "/download" },
  { label: "Community", href: "/#community" },
  { label: "About", href: "/about" }
];

export function Navbar() {
  const pathname = usePathname();
  const [open, setOpen] = useState(false);

  const isActive = (href: string) => {
    if (href === "/") return pathname === "/";
    if (href.startsWith("/#")) return false;
    return pathname?.startsWith(href);
  };

  return (
    <header className="sticky top-0 z-50 border-b border-[rgba(89,197,255,0.22)] bg-[#070D1B]/80 backdrop-blur-xl">
      <div className="mx-auto flex h-16 max-w-[1380px] items-center justify-between px-4 sm:px-6 lg:px-8">
        <Link href="/" className="flex items-center gap-2.5 group">
          <Logo className="w-8 h-8 transition-transform group-hover:scale-105" />
          <span className="text-lg font-bold tracking-tight text-[#F8FAFC]">IPAR</span>
          <span className="hidden sm:inline-block rounded-full border border-[rgba(89,197,255,0.35)] bg-[#14243A]/70 px-2 py-0.5 font-mono text-[11px] text-[#00D9FF]">
            {PROJECT_INFO.releaseTag}
          </span>
        </Link>

        <nav className="hidden lg:flex items-center gap-6" aria-label="Primary navigation">
          {NAV_ITEMS.map((item) => {
            const active = isActive(item.href);
            return (
              <Link
                key={item.label}
                href={item.href}
                className={`relative py-1 text-sm font-medium transition-colors ${
                  active ? "text-[#F8FAFC]" : "text-[#A5B2C5] hover:text-[#00D9FF]"
                }`}
              >
                {item.label}
                {active && (
                  <span className="absolute left-0 right-0 -bottom-1 h-0.5 rounded-full bg-[#00D9FF] shadow-[0_0_10px_#00D9FF]" />
                )}
              </Link>
            );
          })}
          <a
            href={PROJECT_INFO.repoUrl}
            target="_blank"
            rel="noreferrer"
            className="text-sm font-medium text-[#A5B2C5] hover:text-[#00D9FF] transition-colors"
          >
            GitHub
          </a>
          <Link
            href="/docs#getting-started"
            className="glow-pill ml-1 rounded-full px-4 py-2 text-sm font-semibold transition-all"
          >
            Get Started
          </Link>
        </nav>

        <button
          type="button"
          onClick={() => setOpen((v) => !v)}
          className="lg:hidden inline-flex items-center justify-center rounded-lg border border-[rgba(89,197,255,0.3)] bg-[#0B1427] p-2 text-[#F8FAFC] hover:border-[#00D9FF]"
          aria-expanded={open}
          aria-label="Toggle navigation menu"
        >
          {open ? <X className="w-5 h-5" /> : <Menu className="w-5 h-5" />}
        </button>
      </div>

      {open && (
        <div className="lg:hidden border-t border-[rgba(89,197,255,0.2)] bg-[#070D1B]/95 px-4 py-4 space-y-2">
          {NAV_ITEMS.map((item) => (
            <Link
              key={item.label}
              href={item.href}
              onClick={() => setOpen(false)}
              className="flex min-h-[44px] items-center rounded-lg px-3 text-sm font-medium text-[#F8FAFC] hover:bg-[#14243A]"
            >
              {item.label}
            </Link>
          ))}
          <a
            href={PROJECT_INFO.repoUrl}
            target="_blank"
            rel="noreferrer"
            className="flex min-h-[44px] items-center rounded-lg px-3 text-sm font-medium text-[#A5B2C5] hover:bg-[#14243A]"
          >
            GitHub
          </a>
          <Link
            href="/docs#getting-started"
            onClick={() => setOpen(false)}
            className="glow-pill mt-2 flex min-h-[44px] items-center justify-center rounded-full px-4 text-sm font-semibold"
          >
            Get Started
          </Link>
        </div>
      )}
    </header>
  );
}
