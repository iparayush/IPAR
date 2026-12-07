import { Download, Terminal, PackageCheck, Clock } from "lucide-react";
import { PROJECT_INFO } from "@/data/ipar";
import { CodeBlock } from "@/components/CodeBlock";

const PLATFORMS = [
  {
    os: "macOS",
    arch: "Apple Silicon (arm64)",
    version: PROJECT_INFO.version,
    status: "Available",
    available: true,
    cmd: `npx ipar-lang run examples/hello.ipar\n# or download prebuilt tarball:\ncurl -fsSL ${PROJECT_INFO.tarballs.macosArm64} -o ipar-macos.tar.gz`,
    href: PROJECT_INFO.tarballs.macosArm64,
    notes: "Requires Xcode Command Line Tools (clang). Default LLVM IR backend + experimental ARM64 backend."
  },
  {
    os: "Linux",
    arch: "x86_64 (x64)",
    version: PROJECT_INFO.version,
    status: "Available",
    available: true,
    cmd: `curl -fsSL ${PROJECT_INFO.tarballs.linuxX64} -o ipar-linux.tar.gz\ntar -xzf ipar-linux.tar.gz && ./ipar-0.1.0-alpha-linux-x64/bin/iparc --version`,
    href: PROJECT_INFO.tarballs.linuxX64,
    notes: "Requires clang installed via system package manager (sudo apt install clang)."
  },
  {
    os: "macOS",
    arch: "Intel (x86_64)",
    version: "Planned",
    status: "Coming Soon",
    available: false,
    cmd: `git clone ${PROJECT_INFO.repoUrl}.git\ncd IPAR && make && make install`,
    href: null,
    notes: "Prebuilt Intel macOS tarballs are not yet published; compile cleanly from C++20 source."
  },
  {
    os: "Windows",
    arch: "x64",
    version: "Planned",
    status: "Coming Soon",
    available: false,
    cmd: `# Recommended today via WSL2 Ubuntu:\nnpx ipar-lang run examples/hello.ipar`,
    href: null,
    notes: "Native Windows prebuilt binaries are planned; WSL2 Linux x64 builds run today."
  }
];

export default function DownloadPage() {
  return (
    <div className="mx-auto max-w-[1380px] px-4 sm:px-6 lg:px-8 py-12 space-y-10">
      <header className="max-w-3xl space-y-3">
        <p className="font-mono text-xs uppercase tracking-widest text-[#00D9FF]">
          Releases &middot; {PROJECT_INFO.releaseTag}
        </p>
        <h1 className="text-3xl sm:text-4xl font-bold text-[#F8FAFC]">Download IPAR</h1>
        <p className="text-[#A5B2C5] text-base leading-relaxed">
          Official prebuilt archives from GitHub Releases and the <code>ipar-lang</code> npm wrapper. Never invent mirrors—verify SHA256 checksums directly on GitHub.
        </p>
      </header>

      <div className="grid grid-cols-1 gap-6 lg:grid-cols-2">
        {PLATFORMS.map((p) => (
          <article key={`${p.os}-${p.arch}`} className="glass-card rounded-2xl p-6 space-y-4">
            <div className="flex items-start justify-between gap-4">
              <div>
                <h2 className="text-xl font-bold text-[#F8FAFC]">
                  {p.os} &mdash; {p.arch}
                </h2>
                <p className="font-mono text-xs text-[#A5B2C5] mt-0.5">
                  Version: <span className="text-[#00D9FF]">{p.version}</span>
                </p>
              </div>
              <span
                className={`inline-flex items-center gap-1.5 rounded-full px-3 py-1 font-mono text-xs ${
                  p.available
                    ? "bg-emerald-500/15 text-[#7EE787]"
                    : "bg-[#FFD84D]/15 text-[#FFD84D]"
                }`}
              >
                {p.available ? <PackageCheck className="w-3.5 h-3.5" /> : <Clock className="w-3.5 h-3.5" />}
                {p.status}
              </span>
            </div>

            <p className="text-sm text-[#A5B2C5]">{p.notes}</p>

            <CodeBlock filename={`${p.os.toLowerCase()}-install.sh`} language="bash" code={p.cmd} />

            {p.href && (
              <a
                href={p.href}
                className="glow-pill inline-flex items-center gap-2 rounded-full px-5 py-2.5 text-xs font-semibold"
              >
                <Download className="w-4 h-4" />
                Download {p.os} {p.version} Tarball
              </a>
            )}
          </article>
        ))}
      </div>

      <section className="glass-card rounded-2xl p-7 space-y-3">
        <div className="flex items-center gap-2 text-[#00D9FF] font-mono text-xs uppercase tracking-wider">
          <Terminal className="w-4 h-4" />
          <span>Release Notes ({PROJECT_INFO.releaseTag})</span>
        </div>
        <p className="text-sm text-[#A5B2C5] leading-relaxed">
          Includes C++20 compiler <code>iparc</code>, static runtime <code>libipar_runtime.a</code>, standard library modules (<code>math</code>, <code>string</code>, <code>array</code>, <code>io</code>), source formatter <code>iparc fmt</code>, interactive REPL <code>iparc repl</code>, and VS Code grammar.
        </p>
        <a
          href={PROJECT_INFO.changelogUrl}
          target="_blank"
          rel="noreferrer"
          className="inline-block font-mono text-xs text-[#00D9FF] hover:underline"
        >
          View CHANGELOG.md on GitHub &rarr;
        </a>
      </section>
    </div>
  );
}
