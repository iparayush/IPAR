"use client";

import { useEffect, useRef } from "react";
import { EditorState } from "@codemirror/state";
import { EditorView, lineNumbers, highlightActiveLine } from "@codemirror/view";

interface CodeMirrorEditorProps {
  value: string;
  onChange: (next: string) => void;
}

const iparTheme = EditorView.theme(
  {
    "&": {
      color: "#F8FAFC",
      backgroundColor: "#070D1B",
      fontSize: "13.5px",
      fontFamily: "var(--font-mono), ui-monospace, Menlo, monospace",
      height: "360px"
    },
    ".cm-scroller": { overflow: "auto" },
    ".cm-content": { caretColor: "#00D9FF", padding: "12px 0" },
    ".cm-gutters": {
      backgroundColor: "#0B1427",
      color: "#64748B",
      borderRight: "1px solid rgba(89, 197, 255, 0.2)"
    },
    ".cm-activeLine": { backgroundColor: "rgba(32, 188, 235, 0.08)" },
    ".cm-activeLineGutter": { backgroundColor: "rgba(32, 188, 235, 0.14)", color: "#00D9FF" }
  },
  { dark: true }
);

export function CodeMirrorEditor({ value, onChange }: CodeMirrorEditorProps) {
  const hostRef = useRef<HTMLDivElement>(null);
  const viewRef = useRef<EditorView | null>(null);
  const onChangeRef = useRef(onChange);
  onChangeRef.current = onChange;

  useEffect(() => {
    if (!hostRef.current) return;
    const state = EditorState.create({
      doc: value,
      extensions: [
        lineNumbers(),
        highlightActiveLine(),
        iparTheme,
        EditorView.updateListener.of((update) => {
          if (update.docChanged) {
            onChangeRef.current(update.state.doc.toString());
          }
        })
      ]
    });
    const view = new EditorView({ state, parent: hostRef.current });
    viewRef.current = view;
    return () => {
      view.destroy();
      viewRef.current = null;
    };
    // Initialize editor once; external resets sync in effect below
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }, []);

  useEffect(() => {
    const view = viewRef.current;
    if (!view) return;
    const current = view.state.doc.toString();
    if (current !== value) {
      view.dispatch({
        changes: { from: 0, to: current.length, insert: value }
      });
    }
  }, [value]);

  return <div ref={hostRef} className="w-full overflow-hidden" />;
}
