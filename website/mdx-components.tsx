import type { MDXComponents } from "mdx/types";

export function useMDXComponents(components: MDXComponents): MDXComponents {
  return {
    h1: ({ children }) => (
      <h1 className="text-3xl font-bold tracking-tight text-[#F8FAFC] sm:text-4xl mb-4">
        {children}
      </h1>
    ),
    h2: ({ children }) => (
      <h2 className="text-2xl font-semibold text-[#F8FAFC] mt-10 mb-3 border-b border-cyan/20 pb-2">
        {children}
      </h2>
    ),
    p: ({ children }) => (
      <p className="text-[#A5B2C5] leading-7 mb-4">{children}</p>
    ),
    code: ({ children }) => (
      <code className="font-mono text-sm bg-[#14243A]/80 text-[#00D9FF] px-1.5 py-0.5 rounded border border-[#59C5FF]/25">
        {children}
      </code>
    ),
    ...components
  };
}
