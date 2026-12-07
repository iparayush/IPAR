import Link from "next/link";
import { Logo } from "./Logo";
import { PROJECT_INFO } from "@/data/ipar";

export function Footer() {
  return (
    <footer className="border-t border-[rgba(89,197,255,0.2)] bg-[#060B17]/95 mt-20">
      <div className="mx-auto max-w-[1380px] px-4 sm:px-6 lg:px-8 py-12">
        <div className="grid grid-cols-1 gap-10 md:grid-cols-4">
          <div className="md:col-span-1">
            <Link href="/" className="flex items-center gap-2.5 mb-3">
              <Logo className="w-8 h-8" />
              <span className="text-lg font-bold text-[#F8FAFC]">IPAR</span>
            </Link>
            <p className="text-sm text-[#A5B2C5] leading-relaxed">
              A statically typed C++20 compiler targeting native executables via LLVM IR and experimental ARM64.
            </p>
          </div>

          <div>
            <h3 className="text-xs font-semibold uppercase tracking-wider text-[#00D9FF] mb-3">
              Documentation
            </h3>
            <ul className="space-y-2 text-sm text-[#A5B2C5]">
              <li><Link href="/docs" className="hover:text-[#F8FAFC] transition">Language Docs</Link></li>
              <li><Link href="/docs#installation" className="hover:text-[#F8FAFC] transition">Installation</Link></li>
              <li><Link href="/docs#cli-reference" className="hover:text-[#F8FAFC] transition">CLI Reference</Link></li>
              <li><Link href="/playground" className="hover:text-[#F8FAFC] transition">Playground</Link></li>
            </ul>
          </div>

          <div>
            <h3 className="text-xs font-semibold uppercase tracking-wider text-[#00D9FF] mb-3">
              Learn &amp; Get IPAR
            </h3>
            <ul className="space-y-2 text-sm text-[#A5B2C5]">
              <li><Link href="/#learn" className="hover:text-[#F8FAFC] transition">Learning Paths</Link></li>
              <li><Link href="/download" className="hover:text-[#F8FAFC] transition">Downloads</Link></li>
              <li><a href={PROJECT_INFO.bookPdfUrl} target="_blank" rel="noreferrer" className="hover:text-[#F8FAFC] transition">Compiler Book (PDF)</a></li>
              <li><Link href="/about" className="hover:text-[#F8FAFC] transition">About &amp; Roadmap</Link></li>
            </ul>
          </div>

          <div>
            <h3 className="text-xs font-semibold uppercase tracking-wider text-[#00D9FF] mb-3">
              Community
            </h3>
            <ul className="space-y-2 text-sm text-[#A5B2C5]">
              <li><a href={PROJECT_INFO.repoUrl} target="_blank" rel="noreferrer" className="hover:text-[#F8FAFC] transition">GitHub</a></li>
              <li><a href={PROJECT_INFO.issuesUrl} target="_blank" rel="noreferrer" className="hover:text-[#F8FAFC] transition">Issue Tracker</a></li>
              <li><a href={PROJECT_INFO.contributingUrl} target="_blank" rel="noreferrer" className="hover:text-[#F8FAFC] transition">Contributing</a></li>
              <li><a href={PROJECT_INFO.changelogUrl} target="_blank" rel="noreferrer" className="hover:text-[#F8FAFC] transition">Changelog ({PROJECT_INFO.releaseTag})</a></li>
            </ul>
          </div>
        </div>

        <div className="mt-10 flex flex-col sm:flex-row items-center justify-between gap-4 border-t border-[rgba(89,197,255,0.16)] pt-6 text-xs text-[#A5B2C5]">
          <p>Copyright &copy; 2026 {PROJECT_INFO.creator}. Released under the MIT License.</p>
          <p className="font-mono text-[#00D9FF]">iparc {PROJECT_INFO.version} &middot; macOS ARM64 &amp; Linux</p>
        </div>
      </div>
    </footer>
  );
}
