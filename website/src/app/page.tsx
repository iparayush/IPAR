"use client";

import { useState } from "react";
import Link from "next/link";
import { motion, useReducedMotion } from "framer-motion";
import {
  Code2,
  Cpu,
  Layers,
  Terminal,
  BookOpen,
  Braces,
  ArrowRight,
  Download,
  Github,
  Sparkles,
  Users,
  GitPullRequest,
  Bug
} from "lucide-react";
import { HeroEditor } from "@/components/HeroEditor";
import { CodeBlock } from "@/components/CodeBlock";
import { PROJECT_INFO, VERIFIED_EXAMPLES } from "@/data/ipar";

const FEATURES = [
  {
    icon: Code2,
    title: "Simple Syntax",
    desc: "Learn programming through readable, brace-scoped code with clean functions and type inference."
  },
  {
    icon: Cpu,
    title: "Compiler Engineering",
    desc: "Explore how a C++20 compiler processes tokens, builds ASTs, checks types, and lowers IR."
  },
  {
    icon: Layers,
    title: "Native Compilation",
    desc: "See how LLVM IR and host clang generate fast native executables without a VM."
  },
  {
    icon: Terminal,
    title: "Developer Tools",
    desc: "Inspect IR/assembly with iparc emit-ir, emit-llvm, emit-asm, fmt, repl, and doctor."
  },
  {
    icon: BookOpen,
    title: "Language Overview",
    desc: "Understand variables, loops, arrays, structs, imports, and diagnostics end to end."
  },
  {
    icon: Braces,
    title: "Real-World Examples",
    desc: "Practice with 16 verified programs—from Fibonacci recursion to bubble sort and file I/O."
  }
];

const PIPELINE_STEPS = [
  "IPAR Source",
  "Lexer",
  "Parser",
  "AST",
  "Semantic Analysis",
  "LLVM IR",
  "Native Executable"
];

const LEARNING_PATHS = [
  {
    level: "01 // Beginner",
    title: "Programming Basics",
    desc: "Start with Hello World, variables, types, conditionals, loops, and functions.",
    href: "/docs#getting-started"
  },
  {
    level: "02 // Intermediate",
    title: "Collections & Modules",
    desc: "Work with dynamic [T] and fixed [T; N] arrays, structs, strings, and stdlib imports.",
    href: "/docs#arrays"
  },
  {
    level: "03 // Compiler Engineering",
    title: "Inside iparc",
    desc: "Inspect tokens, Pratt parsing, symbol tables, hoisted IR allocas, and LLVM IR output.",
    href: "/docs#compiler-architecture"
  },
  {
    level: "04 // Advanced Development",
    title: "Native & ARM64 Codegen",
    desc: "Explore AAPCS64 assembly emission, C runtime linking, and compiler test suites.",
    href: "/docs#llvm-backend"
  }
];

export default function HomePage() {
  const prefersReduced = useReducedMotion();
  const [firstProgramId, setFirstProgramId] = useState("math");
  const activeFirstExample =
    VERIFIED_EXAMPLES.find((e) => e.id === firstProgramId) || VERIFIED_EXAMPLES[1];

  return (
    <div className="pb-12">
      {/* Hero Section */}
      <section className="mx-auto max-w-[1380px] px-4 sm:px-6 lg:px-8 pt-12 pb-16 lg:pt-20 lg:pb-24">
        <div className="grid grid-cols-1 gap-12 lg:grid-cols-12 lg:items-center">
          <motion.div
            initial={prefersReduced ? false : { opacity: 0, y: 18 }}
            animate={{ opacity: 1, y: 0 }}
            transition={{ duration: 0.45 }}
            className="lg:col-span-6 space-y-6"
          >
            <div className="inline-flex items-center gap-2 rounded-full border border-[rgba(89,197,255,0.35)] bg-[#14243A]/70 px-3.5 py-1 text-xs font-mono text-[#00D9FF]">
              <Sparkles className="w-3.5 h-3.5 text-[#FFD84D]" />
              <span>{PROJECT_INFO.releaseTag} &middot; C++20 + LLVM Backend</span>
            </div>

            <h1 className="text-4xl font-extrabold tracking-tight leading-[1.08] sm:text-5xl lg:text-6xl">
              <span className="block text-[#F8FAFC]">Meet IPAR.</span>
              <span className="block bg-gradient-to-r from-[#20BCEB] to-[#00D9FF] bg-clip-text text-transparent">
                Build Your
              </span>
              <span className="block text-[#FFD84D]">Own Logic.</span>
            </h1>

            <p className="text-lg font-semibold text-[#F8FAFC]">
              {PROJECT_INFO.tagline}
            </p>

            <p className="max-w-xl text-base text-[#A5B2C5] leading-relaxed">
              A modern programming language project focused on understanding programming, compiler engineering, and native machine code.
            </p>

            <div className="flex flex-wrap items-center gap-3.5 pt-1">
              <Link
                href="/docs#getting-started"
                className="glow-pill inline-flex items-center gap-2 rounded-full px-6 py-3 text-sm font-semibold transition-all"
              >
                <span>Get Started</span>
                <ArrowRight className="w-4 h-4" />
              </Link>
              <Link
                href="/docs"
                className="inline-flex items-center gap-2 rounded-full border border-[rgba(89,197,255,0.4)] bg-[#0B1427]/80 px-5 py-3 text-sm font-medium text-[#F8FAFC] hover:border-[#00D9FF] hover:shadow-glow transition-all"
              >
                Read Documentation
              </Link>
              <a
                href={PROJECT_INFO.repoUrl}
                target="_blank"
                rel="noreferrer"
                className="inline-flex items-center gap-2 rounded-full border border-[rgba(89,197,255,0.28)] bg-[#0B1427]/60 px-5 py-3 text-sm font-medium text-[#A5B2C5] hover:text-[#F8FAFC] hover:border-[#00D9FF] transition-all"
              >
                <Github className="w-4 h-4" />
                <span>View on GitHub</span>
              </a>
            </div>
          </motion.div>

          <motion.div
            initial={prefersReduced ? false : { opacity: 0, y: 22 }}
            animate={{ opacity: 1, y: 0 }}
            transition={{ duration: 0.5, delay: 0.1 }}
            className="lg:col-span-6"
          >
            <HeroEditor />
          </motion.div>
        </div>
      </section>

      {/* Features Section */}
      <section className="mx-auto max-w-[1380px] px-4 sm:px-6 lg:px-8 py-14">
        <div className="mb-10">
          <p className="font-mono text-xs uppercase tracking-widest text-[#00D9FF] mb-2">
            Core Capabilities
          </p>
          <h2 className="text-3xl font-bold tracking-tight text-[#F8FAFC] sm:text-4xl">
            Everything You Need to Explore IPAR
          </h2>
        </div>

        <div className="grid grid-cols-1 gap-6 md:grid-cols-2 lg:grid-cols-3">
          {FEATURES.map((feat, idx) => {
            const Icon = feat.icon;
            return (
              <motion.article
                key={feat.title}
                initial={prefersReduced ? false : { opacity: 0, y: 16 }}
                whileInView={{ opacity: 1, y: 0 }}
                viewport={{ once: true, amount: 0.2 }}
                transition={{ duration: 0.35, delay: idx * 0.04 }}
                className="glass-card rounded-2xl p-6 transition-all duration-200 hover:-translate-y-1 flex flex-col justify-between"
              >
                <div>
                  <div className="mb-4 inline-flex h-11 w-11 items-center justify-center rounded-xl border border-[rgba(0,217,255,0.35)] bg-[#070D1B]/80 text-[#00D9FF]">
                    <Icon className="w-5 h-5" />
                  </div>
                  <h3 className="text-lg font-semibold text-[#F8FAFC] mb-2">{feat.title}</h3>
                  <p className="text-sm text-[#A5B2C5] leading-relaxed">{feat.desc}</p>
                </div>
                <div className="mt-5 flex items-center gap-2">
                  <span className="h-1.5 w-6 rounded-full bg-[#FFD84D]" />
                  <span className="h-1.5 w-6 rounded-full bg-[#20BCEB]" />
                </div>
              </motion.article>
            );
          })}
        </div>
      </section>

      {/* Section A — Write Your First Program */}
      <section className="mx-auto max-w-[1380px] px-4 sm:px-6 lg:px-8 py-14">
        <div className="flex flex-col md:flex-row md:items-end justify-between gap-4 mb-6">
          <div>
            <p className="font-mono text-xs uppercase tracking-widest text-[#00D9FF] mb-2">
              Section A &middot; Verified Repository Code
            </p>
            <h2 className="text-2xl font-bold text-[#F8FAFC] sm:text-3xl">
              Write Your First Program
            </h2>
          </div>
          <div className="flex flex-wrap gap-2">
            {["hello", "math", "primes", "struct_demo", "sorting"].map((id) => (
              <button
                key={id}
                type="button"
                onClick={() => setFirstProgramId(id)}
                className={`rounded-lg px-3 py-1.5 font-mono text-xs border transition ${
                  firstProgramId === id
                    ? "border-[#00D9FF] bg-[#14243A] text-[#00D9FF]"
                    : "border-[rgba(89,197,255,0.22)] bg-[#0B1427] text-[#A5B2C5] hover:text-[#F8FAFC]"
                }`}
              >
                {id}.ipar
              </button>
            ))}
          </div>
        </div>
        <CodeBlock
          filename={activeFirstExample.file}
          code={activeFirstExample.code}
          commandPrompt={`$ iparc run ${activeFirstExample.file}`}
          output={activeFirstExample.output}
        />
      </section>

      {/* Section B & C — Why IPAR + Compiler Pipeline */}
      <section className="mx-auto max-w-[1380px] px-4 sm:px-6 lg:px-8 py-14">
        <div className="grid grid-cols-1 gap-8 lg:grid-cols-12">
          <div className="glass-card rounded-2xl p-7 lg:col-span-5">
            <p className="font-mono text-xs uppercase tracking-widest text-[#FFD84D] mb-2">
              Why IPAR?
            </p>
            <h2 className="text-2xl font-bold text-[#F8FAFC] mb-3">
              Clarity at the surface, native binaries underneath.
            </h2>
            <p className="text-sm text-[#A5B2C5] leading-relaxed mb-4">
              Most languages force a trade-off: high-level scripting languages hide the CPU behind interpreters or VMs, while legacy systems toolchains bury beginners under headers and obscure flags.
            </p>
            <p className="text-sm text-[#A5B2C5] leading-relaxed">
              IPAR pairs readable braces-and-types syntax with a compact C++20 compiler (<code>iparc</code>) and C runtime (<code>libipar_runtime.a</code>) so developers can write fast native code and inspect every stage along the way.
            </p>
          </div>

          <div className="glass-card rounded-2xl p-7 lg:col-span-7 flex flex-col justify-between">
            <div>
              <p className="font-mono text-xs uppercase tracking-widest text-[#00D9FF] mb-2">
                How the Compiler Works
              </p>
              <h2 className="text-2xl font-bold text-[#F8FAFC] mb-5">
                Transparent Seven-Stage Pipeline
              </h2>
            </div>

            <div className="flex flex-wrap items-center gap-2.5">
              {PIPELINE_STEPS.map((step, i) => (
                <div key={step} className="flex items-center gap-2.5">
                  <div className="rounded-lg border border-[rgba(0,217,255,0.35)] bg-[#070D1B]/90 px-3.5 py-2.5 font-mono text-xs text-[#F8FAFC]">
                    <span className="text-[#00D9FF] mr-1.5">0{i + 1}</span>
                    {step}
                  </div>
                  {i < PIPELINE_STEPS.length - 1 && (
                    <ArrowRight className="w-4 h-4 text-[#20BCEB]" aria-hidden="true" />
                  )}
                </div>
              ))}
            </div>

            <p className="mt-5 text-xs text-[#A5B2C5]">
              Default: host-triple LLVM IR compiled and linked with host <code className="text-[#00D9FF]">clang</code>. Experimental <code className="text-[#FFD84D]">--backend arm64</code> emits integer-only AArch64 assembly.
            </p>
          </div>
        </div>
      </section>

      {/* Section D — Learn IPAR */}
      <section id="learn" className="mx-auto max-w-[1380px] px-4 sm:px-6 lg:px-8 py-14 scroll-mt-20">
        <div className="mb-8">
          <p className="font-mono text-xs uppercase tracking-widest text-[#00D9FF] mb-2">
            Guided Tracks
          </p>
          <h2 className="text-2xl font-bold text-[#F8FAFC] sm:text-3xl">Learn IPAR</h2>
        </div>
        <div className="grid grid-cols-1 gap-5 sm:grid-cols-2 lg:grid-cols-4">
          {LEARNING_PATHS.map((track) => (
            <Link
              key={track.title}
              href={track.href}
              className="glass-card rounded-2xl p-6 transition hover:-translate-y-1 flex flex-col justify-between"
            >
              <div>
                <p className="font-mono text-xs text-[#FFD84D] mb-2">{track.level}</p>
                <h3 className="text-lg font-semibold text-[#F8FAFC] mb-2">{track.title}</h3>
                <p className="text-sm text-[#A5B2C5] leading-relaxed">{track.desc}</p>
              </div>
              <span className="mt-4 inline-flex items-center gap-1.5 text-xs font-mono text-[#00D9FF]">
                Start track <ArrowRight className="w-3.5 h-3.5" />
              </span>
            </Link>
          ))}
        </div>
      </section>

      {/* Section E — Installation */}
      <section className="mx-auto max-w-[1380px] px-4 sm:px-6 lg:px-8 py-14">
        <div className="flex flex-col sm:flex-row sm:items-end justify-between gap-4 mb-8">
          <div>
            <p className="font-mono text-xs uppercase tracking-widest text-[#00D9FF] mb-2">
              Platform Matrix
            </p>
            <h2 className="text-2xl font-bold text-[#F8FAFC] sm:text-3xl">Installation</h2>
          </div>
          <Link href="/download" className="text-sm font-mono text-[#00D9FF] hover:underline">
            All download options &rarr;
          </Link>
        </div>

        <div className="grid grid-cols-1 gap-5 sm:grid-cols-2 lg:grid-cols-4">
          <div className="glass-card rounded-2xl p-5 flex flex-col justify-between">
            <div>
              <div className="flex items-center justify-between mb-2">
                <h3 className="font-semibold text-[#F8FAFC]">macOS ARM64</h3>
                <span className="rounded bg-emerald-500/15 px-2 py-0.5 font-mono text-[11px] text-[#7EE787]">
                  Available
                </span>
              </div>
              <p className="text-xs text-[#A5B2C5] mb-3">
                Prebuilt <code>{PROJECT_INFO.releaseTag}</code> tarball &amp; <code>npx ipar-lang</code>. Requires Xcode CLT <code>clang</code>.
              </p>
            </div>
            <a
              href={PROJECT_INFO.tarballs.macosArm64}
              className="inline-flex items-center gap-1.5 font-mono text-xs text-[#00D9FF] hover:underline"
            >
              <Download className="w-3.5 h-3.5" /> Download .tar.gz
            </a>
          </div>

          <div className="glass-card rounded-2xl p-5 flex flex-col justify-between">
            <div>
              <div className="flex items-center justify-between mb-2">
                <h3 className="font-semibold text-[#F8FAFC]">Linux x64</h3>
                <span className="rounded bg-emerald-500/15 px-2 py-0.5 font-mono text-[11px] text-[#7EE787]">
                  Available
                </span>
              </div>
              <p className="text-xs text-[#A5B2C5] mb-3">
                Prebuilt <code>{PROJECT_INFO.releaseTag}</code> tarball &amp; source build. Requires <code>clang</code>.
              </p>
            </div>
            <a
              href={PROJECT_INFO.tarballs.linuxX64}
              className="inline-flex items-center gap-1.5 font-mono text-xs text-[#00D9FF] hover:underline"
            >
              <Download className="w-3.5 h-3.5" /> Download .tar.gz
            </a>
          </div>

          <div className="glass-card rounded-2xl p-5 flex flex-col justify-between opacity-85">
            <div>
              <div className="flex items-center justify-between mb-2">
                <h3 className="font-semibold text-[#F8FAFC]">macOS Intel</h3>
                <span className="rounded bg-[#FFD84D]/15 px-2 py-0.5 font-mono text-[11px] text-[#FFD84D]">
                  Coming Soon
                </span>
              </div>
              <p className="text-xs text-[#A5B2C5]">
                Prebuilt x86_64 macOS tarballs are not yet published; build from source with <code>make</code>.
              </p>
            </div>
          </div>

          <div className="glass-card rounded-2xl p-5 flex flex-col justify-between opacity-85">
            <div>
              <div className="flex items-center justify-between mb-2">
                <h3 className="font-semibold text-[#F8FAFC]">Windows</h3>
                <span className="rounded bg-[#FFD84D]/15 px-2 py-0.5 font-mono text-[11px] text-[#FFD84D]">
                  Coming Soon
                </span>
              </div>
              <p className="text-xs text-[#A5B2C5]">
                Native Windows binaries are planned; WSL2 Linux x64 builds run cleanly today.
              </p>
            </div>
          </div>
        </div>
      </section>

      {/* Section F & G — Latest Updates & Community */}
      <section id="community" className="mx-auto max-w-[1380px] px-4 sm:px-6 lg:px-8 py-14 scroll-mt-20">
        <div className="grid grid-cols-1 gap-8 lg:grid-cols-2">
          <div className="glass-card rounded-2xl p-7">
            <p className="font-mono text-xs uppercase tracking-widest text-[#00D9FF] mb-2">
              Latest Updates
            </p>
            <h2 className="text-2xl font-bold text-[#F8FAFC] mb-4">
              Release {PROJECT_INFO.releaseTag}
            </h2>
            <ul className="space-y-3 text-sm text-[#A5B2C5]">
              <li>
                <strong className="text-[#F8FAFC]">GitHub Release &amp; npm CLI:</strong> Published macOS ARM64 &amp; Linux x64 release tarballs and <code>npx ipar-lang</code> wrapper.
              </li>
              <li>
                <strong className="text-[#F8FAFC]">Verified Test Suites:</strong> 24 native C++ unit/E2E/fuzz tests and 24 Python integration tests passing on macOS and Ubuntu.
              </li>
              <li>
                <strong className="text-[#F8FAFC]">30-Chapter Book PDF:</strong> Includes language guide and full compiler architecture walkthrough.
              </li>
            </ul>
            <a
              href={PROJECT_INFO.changelogUrl}
              target="_blank"
              rel="noreferrer"
              className="mt-5 inline-flex items-center gap-1.5 font-mono text-xs text-[#00D9FF] hover:underline"
            >
              Read full CHANGELOG.md <ArrowRight className="w-3.5 h-3.5" />
            </a>
          </div>

          <div className="glass-card rounded-2xl p-7">
            <p className="font-mono text-xs uppercase tracking-widest text-[#FFD84D] mb-2">
              Community &amp; Open Source
            </p>
            <h2 className="text-2xl font-bold text-[#F8FAFC] mb-4">
              Built in the Open
            </h2>
            <p className="text-sm text-[#A5B2C5] leading-relaxed mb-6">
              Report compiler diagnostics bugs, contribute regression tests in <code>tests/</code>, or help expand standard library helpers and ARM64 backend coverage.
            </p>
            <div className="flex flex-wrap gap-3">
              <a
                href={PROJECT_INFO.repoUrl}
                target="_blank"
                rel="noreferrer"
                className="inline-flex items-center gap-2 rounded-xl border border-[rgba(89,197,255,0.35)] bg-[#070D1B] px-4 py-2.5 text-xs font-mono text-[#F8FAFC] hover:border-[#00D9FF]"
              >
                <Users className="w-4 h-4 text-[#00D9FF]" /> GitHub Repo
              </a>
              <a
                href={PROJECT_INFO.issuesUrl}
                target="_blank"
                rel="noreferrer"
                className="inline-flex items-center gap-2 rounded-xl border border-[rgba(89,197,255,0.35)] bg-[#070D1B] px-4 py-2.5 text-xs font-mono text-[#F8FAFC] hover:border-[#00D9FF]"
              >
                <Bug className="w-4 h-4 text-[#FFD84D]" /> Report Issue
              </a>
              <a
                href={PROJECT_INFO.contributingUrl}
                target="_blank"
                rel="noreferrer"
                className="inline-flex items-center gap-2 rounded-xl border border-[rgba(89,197,255,0.35)] bg-[#070D1B] px-4 py-2.5 text-xs font-mono text-[#F8FAFC] hover:border-[#00D9FF]"
              >
                <GitPullRequest className="w-4 h-4 text-[#20BCEB]" /> Contribute
              </a>
            </div>
          </div>
        </div>
      </section>
    </div>
  );
}
