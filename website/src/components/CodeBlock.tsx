"use client";

import { useState } from "react";
import { Check, Copy } from "lucide-react";
import { tokenizeIpar, TOKEN_CLASSES } from "@/lib/highlight";

interface CodeBlockProps {
  filename: string;
  code: string;
  language?: "ipar" | "bash" | "text";
  output?: string;
  commandPrompt?: string;
}

export function CodeBlock({
  filename,
  code,
  language = "ipar",
  output,
  commandPrompt
}: CodeBlockProps) {
  const [copied, setCopied] = useState(false);

  const handleCopy = async () => {
    try {
      await navigator.clipboard.writeText(code);
      setCopied(true);
      setTimeout(() => setCopied(false), 1500);
    } catch {
      // Ignore clipboard failures
    }
  };

  const lines = code.split("\n");

  return (
    <div className="editor-glow rounded-xl bg-[#070D1B]/95 overflow-hidden">
      <div className="flex items-center justify-between gap-3 px-4 py-2.5 bg-[#0B1427] border-b border-[rgba(89,197,255,0.22)]">
        <div className="flex items-center gap-3 min-w-0">
          <div className="flex items-center gap-1.5" aria-hidden="true">
            <span className="h-2.5 w-2.5 rounded-full bg-rose-400/75" />
            <span className="h-2.5 w-2.5 rounded-full bg-amber-400/75" />
            <span className="h-2.5 w-2.5 rounded-full bg-emerald-400/75" />
          </div>
          <span className="font-mono text-xs text-[#F8FAFC] bg-[#14243A] border border-[rgba(89,197,255,0.28)] px-2.5 py-0.5 rounded truncate">
            {filename}
          </span>
        </div>
        <button
          type="button"
          onClick={handleCopy}
          className="inline-flex items-center gap-1.5 font-mono text-xs px-2.5 py-1 rounded border border-[rgba(89,197,255,0.3)] bg-[#14243A]/70 text-[#F8FAFC] hover:border-[#00D9FF] hover:text-[#00D9FF] transition shrink-0"
          aria-label={`Copy ${filename}`}
        >
          {copied ? <Check className="w-3.5 h-3.5 text-[#7EE787]" /> : <Copy className="w-3.5 h-3.5" />}
          <span>{copied ? "Copied" : "Copy"}</span>
        </button>
      </div>

      <pre className="p-4 overflow-x-auto font-mono text-[13px] leading-relaxed text-[#F8FAFC] tab-[4]">
        <code>
          {lines.map((line, i) => (
            <span key={i} className="grid grid-cols-[2rem_minmax(0,1fr)] gap-3">
              <span className="select-none text-right text-[#64748B]" aria-hidden="true">
                {i + 1}
              </span>
              <span>
                {language === "ipar"
                  ? tokenizeIpar(line).map((tok, j) => (
                      <span key={j} className={TOKEN_CLASSES[tok.type]}>
                        {tok.text}
                      </span>
                    ))
                  : line || " "}
              </span>
            </span>
          ))}
        </code>
      </pre>

      {output !== undefined && (
        <div className="border-t border-[rgba(89,197,255,0.2)] bg-[#050914] px-4 py-3 font-mono text-xs">
          {commandPrompt && (
            <div className="flex items-center justify-between text-[#A5B2C5] mb-1.5">
              <span>{commandPrompt}</span>
              <span className="text-[#00D9FF]/80">sample output &middot; exit 0</span>
            </div>
          )}
          <pre className="text-[#7EE787] whitespace-pre-wrap">{output}</pre>
        </div>
      )}
    </div>
  );
}
