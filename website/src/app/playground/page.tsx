"use client";

import { useState } from "react";
import Link from "next/link";
import { Play, RotateCcw, Copy, Check, Terminal as TerminalIcon, AlertCircle } from "lucide-react";
import { VERIFIED_EXAMPLES } from "@/data/ipar";
import { CodeMirrorEditor } from "@/components/CodeMirrorEditor";

export default function PlaygroundPage() {
  const [selectedId, setSelectedId] = useState(VERIFIED_EXAMPLES[0].id);
  const currentPreset =
    VERIFIED_EXAMPLES.find((e) => e.id === selectedId) || VERIFIED_EXAMPLES[0];

  const [code, setCode] = useState(currentPreset.code);
  const [output, setOutput] = useState(currentPreset.output);
  const [statusNote, setStatusNote] = useState(
    `Preview output (pre-recorded from $ iparc run ${currentPreset.file})`
  );
  const [copied, setCopied] = useState(false);

  const handleSelectExample = (id: string) => {
    const found = VERIFIED_EXAMPLES.find((e) => e.id === id) || VERIFIED_EXAMPLES[0];
    setSelectedId(found.id);
    setCode(found.code);
    setOutput(found.output);
    setStatusNote(`Preview output (pre-recorded from $ iparc run ${found.file})`);
  };

  const handleRun = () => {
    const exactMatch = VERIFIED_EXAMPLES.find(
      (ex) => ex.code.trim() === code.trim()
    );
    if (exactMatch) {
      setOutput(exactMatch.output);
      setStatusNote(`Preview output (pre-recorded from $ iparc run ${exactMatch.file})`);
    } else {
      setOutput(
        `[Preview Editor] Custom code is not compiled in the browser.\n` +
          `IPAR compiles natively via LLVM + clang.\n\n` +
          `Save your code as main.ipar and run locally:\n` +
          `  npx ipar-lang run main.ipar\n` +
          `  # or: iparc run main.ipar`
      );
      setStatusNote("Preview mode: local iparc installation required for custom edits");
    }
  };

  const handleReset = () => {
    setCode(currentPreset.code);
    setOutput(currentPreset.output);
    setStatusNote(`Preview output (pre-recorded from $ iparc run ${currentPreset.file})`);
  };

  const handleCopy = async () => {
    try {
      await navigator.clipboard.writeText(code);
      setCopied(true);
      setTimeout(() => setCopied(false), 1500);
    } catch {
      // Ignore clipboard failure
    }
  };

  return (
    <div className="mx-auto max-w-[1380px] px-4 sm:px-6 lg:px-8 py-10 space-y-6">
      <div className="flex flex-col md:flex-row md:items-end justify-between gap-4">
        <div>
          <p className="font-mono text-xs uppercase tracking-widest text-[#00D9FF] mb-1.5">
            Preview Editor &middot; CodeMirror 6
          </p>
          <h1 className="text-3xl font-bold text-[#F8FAFC]">IPAR Playground (Preview)</h1>
          <p className="text-sm text-[#A5B2C5] mt-1">
            Inspect and edit IPAR examples with CodeMirror. Live compilation happens natively on your machine—see{" "}
            <Link href="/download" className="text-[#00D9FF] hover:underline">
              Downloads
            </Link>{" "}
            to run custom programs with <code>iparc</code>.
          </p>
        </div>

        <div className="flex flex-wrap items-center gap-2 max-w-full">
          <select
            value={selectedId}
            onChange={(e) => handleSelectExample(e.target.value)}
            className="w-full sm:w-auto max-w-full min-w-0 rounded-lg border border-[rgba(89,197,255,0.35)] bg-[#0B1427] px-3 py-2 font-mono text-xs text-[#F8FAFC]"
            aria-label="Choose example program"
          >
            {VERIFIED_EXAMPLES.map((ex) => (
              <option key={ex.id} value={ex.id}>
                {ex.file} — {ex.title}
              </option>
            ))}
          </select>
          <button
            type="button"
            onClick={handleRun}
            className="glow-pill inline-flex items-center gap-1.5 rounded-lg px-4 py-2 font-mono text-xs font-semibold"
          >
            <Play className="w-3.5 h-3.5" /> Run (Preview)
          </button>
          <button
            type="button"
            onClick={handleReset}
            className="inline-flex items-center gap-1.5 rounded-lg border border-[rgba(89,197,255,0.3)] bg-[#0B1427] px-3 py-2 font-mono text-xs text-[#F8FAFC] hover:border-[#00D9FF]"
          >
            <RotateCcw className="w-3.5 h-3.5" /> Reset
          </button>
          <button
            type="button"
            onClick={handleCopy}
            className="inline-flex items-center gap-1.5 rounded-lg border border-[rgba(89,197,255,0.3)] bg-[#0B1427] px-3 py-2 font-mono text-xs text-[#F8FAFC] hover:border-[#00D9FF]"
          >
            {copied ? <Check className="w-3.5 h-3.5 text-[#7EE787]" /> : <Copy className="w-3.5 h-3.5" />}
            <span>{copied ? "Copied" : "Copy"}</span>
          </button>
        </div>
      </div>

      <div className="grid grid-cols-1 gap-6 lg:grid-cols-2">
        <div className="editor-glow rounded-2xl overflow-hidden bg-[#070D1B]">
          <div className="flex items-center justify-between border-b border-[rgba(89,197,255,0.22)] bg-[#0B1427] px-4 py-2.5 font-mono text-xs text-[#F8FAFC]">
            <span>{currentPreset.file}</span>
            <span className="text-[#FFD84D]">Preview Editor</span>
          </div>
          <CodeMirrorEditor value={code} onChange={setCode} />
        </div>

        <div className="editor-glow rounded-2xl overflow-hidden bg-[#040812] flex flex-col">
          <div className="flex items-center justify-between border-b border-[rgba(89,197,255,0.22)] bg-[#0B1427] px-4 py-2.5 font-mono text-xs text-[#F8FAFC]">
            <span className="inline-flex items-center gap-2">
              <TerminalIcon className="w-3.5 h-3.5 text-[#00D9FF]" />
              Terminal Output
            </span>
            <span className="text-[#00D9FF]">preview</span>
          </div>
          <div className="p-4 flex-1 font-mono text-xs space-y-3">
            <div className="flex items-center gap-2 rounded-lg border border-[rgba(89,197,255,0.2)] bg-[#0B1427]/80 px-3 py-2 text-[#A5B2C5]">
              <AlertCircle className="w-4 h-4 text-[#FFD84D] shrink-0" />
              <span>{statusNote}</span>
            </div>
            <pre className="text-[#7EE787] whitespace-pre-wrap leading-relaxed">{output}</pre>
          </div>
        </div>
      </div>
    </div>
  );
}
