import type { Config } from "tailwindcss";

const config: Config = {
  content: [
    "./src/pages/**/*.{js,ts,jsx,tsx,mdx}",
    "./src/components/**/*.{js,ts,jsx,tsx,mdx}",
    "./src/app/**/*.{js,ts,jsx,tsx,mdx}",
    "./mdx-components.tsx"
  ],
  theme: {
    extend: {
      colors: {
        bg: "var(--bg)",
        "bg-secondary": "var(--bg-secondary)",
        surface: "var(--surface)",
        primary: "var(--primary)",
        cyan: "var(--cyan)",
        yellow: "var(--yellow)",
        ink: "var(--text)",
        muted: "var(--muted)"
      },
      fontFamily: {
        sans: ["var(--font-inter)", "system-ui", "-apple-system", "sans-serif"],
        mono: ["var(--font-mono)", "ui-monospace", "Menlo", "Monaco", "monospace"]
      },
      boxShadow: {
        glow: "0 0 28px rgba(32, 188, 235, 0.35)",
        "glow-strong": "0 0 38px rgba(0, 217, 255, 0.45)",
        card: "0 18px 50px rgba(3, 8, 20, 0.6)"
      }
    }
  },
  plugins: []
};

export default config;
