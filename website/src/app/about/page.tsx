import { Layers, Cpu, Compass, User } from "lucide-react";
import { PROJECT_INFO } from "@/data/ipar";

export default function AboutPage() {
  return (
    <div className="mx-auto max-w-[1380px] px-4 sm:px-6 lg:px-8 py-12 space-y-12">
      <header className="max-w-3xl space-y-4">
        <p className="font-mono text-xs uppercase tracking-widest text-[#00D9FF]">
          About the Project
        </p>
        <h1 className="text-4xl sm:text-5xl font-bold text-[#F8FAFC]">
          A Language Built From Curiosity.
        </h1>
        <p className="text-lg text-[#A5B2C5] leading-relaxed">
          IPAR is a programming language project created by {PROJECT_INFO.creator}. It explores programming language design, compiler engineering, and native machine code generation.
        </p>
      </header>

      <div className="grid grid-cols-1 gap-6 md:grid-cols-2">
        <article className="glass-card rounded-2xl p-6 space-y-3">
          <div className="inline-flex h-10 w-10 items-center justify-center rounded-xl border border-[rgba(0,217,255,0.35)] bg-[#070D1B] text-[#00D9FF]">
            <Compass className="w-5 h-5" />
          </div>
          <h2 className="text-xl font-bold text-[#F8FAFC]">Project Vision &amp; Philosophy</h2>
          <p className="text-sm text-[#A5B2C5] leading-relaxed">
            Compilers shouldn&apos;t feel like unreachable black boxes. IPAR keeps its syntax clean enough for newcomers while keeping its C++20 compiler passes modular and documented alongside a 30-chapter textbook.
          </p>
        </article>

        <article className="glass-card rounded-2xl p-6 space-y-3">
          <div className="inline-flex h-10 w-10 items-center justify-center rounded-xl border border-[rgba(0,217,255,0.35)] bg-[#070D1B] text-[#FFD84D]">
            <User className="w-5 h-5" />
          </div>
          <h2 className="text-xl font-bold text-[#F8FAFC]">Creator</h2>
          <p className="text-sm text-[#A5B2C5] leading-relaxed">
            Designed and authored by <strong className="text-[#F8FAFC]">{PROJECT_INFO.creator}</strong> as an open-source MIT-licensed systems programming language and educational compiler project.
          </p>
        </article>

        <article className="glass-card rounded-2xl p-6 space-y-3">
          <div className="inline-flex h-10 w-10 items-center justify-center rounded-xl border border-[rgba(0,217,255,0.35)] bg-[#070D1B] text-[#00D9FF]">
            <Cpu className="w-5 h-5" />
          </div>
          <h2 className="text-xl font-bold text-[#F8FAFC]">Technology Stack</h2>
          <p className="text-sm text-[#A5B2C5] leading-relaxed">
            C++20 compiler frontend and IR generator, host-triple LLVM IR backend (default), experimental integer-only ARM64 assembly emitter, C99 static runtime (<code>libipar_runtime.a</code>), and host <code>clang</code> linking.
          </p>
        </article>

        <article className="glass-card rounded-2xl p-6 space-y-3">
          <div className="inline-flex h-10 w-10 items-center justify-center rounded-xl border border-[rgba(0,217,255,0.35)] bg-[#070D1B] text-[#20BCEB]">
            <Layers className="w-5 h-5" />
          </div>
          <h2 className="text-xl font-bold text-[#F8FAFC]">Development Roadmap</h2>
          <ul className="text-sm text-[#A5B2C5] space-y-1.5">
            <li><strong className="text-[#F8FAFC]">v0.1.0-alpha:</strong> Native LLVM backend, types, arrays, structs, imports, stdlib, fmt, repl.</li>
            <li><strong className="text-[#F8FAFC]">v0.2:</strong> Tagged enums, pattern matching, <code>Result&lt;T, E&gt;</code>, and ARM64 float parity.</li>
            <li><strong className="text-[#F8FAFC]">v0.3:</strong> <code>ipm</code> package manager, Language Server Protocol (LSP), and WebAssembly tooling.</li>
          </ul>
        </article>
      </div>
    </div>
  );
}
