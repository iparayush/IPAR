export function BackgroundFx() {
  return (
    <div className="pointer-events-none fixed inset-0 -z-10 overflow-hidden" aria-hidden="true">
      {/* Subtle blue grid */}
      <div className="absolute inset-0 bg-tech-grid opacity-80" />

      {/* Radial cyan & navy atmospheric glows */}
      <div
        className="absolute -top-40 right-[8%] h-[520px] w-[520px] rounded-full opacity-35 blur-[120px]"
        style={{ background: "radial-gradient(circle, rgba(0,217,255,0.42) 0%, transparent 70%)" }}
      />
      <div
        className="absolute top-[42%] -left-40 h-[440px] w-[440px] rounded-full opacity-20 blur-[130px]"
        style={{ background: "radial-gradient(circle, rgba(32,188,235,0.4) 0%, transparent 70%)" }}
      />

      {/* Lightweight flowing SVG waves */}
      <svg
        className="animate-wave absolute top-20 left-0 w-[115%] max-w-none opacity-25"
        viewBox="0 0 1440 320"
        fill="none"
      >
        <path
          d="M0 190 C280 110, 560 270, 900 180 C1140 120, 1300 195, 1440 155"
          stroke="url(#waveGrad1)"
          strokeWidth="1.5"
        />
        <path
          d="M0 225 C340 150, 660 285, 980 205 C1200 150, 1340 225, 1440 195"
          stroke="url(#waveGrad2)"
          strokeWidth="1"
        />
        <defs>
          <linearGradient id="waveGrad1" x1="0" y1="0" x2="1440" y2="0" gradientUnits="userSpaceOnUse">
            <stop offset="0%" stopColor="rgba(32,188,235,0)" />
            <stop offset="50%" stopColor="rgba(0,217,255,0.55)" />
            <stop offset="100%" stopColor="rgba(32,188,235,0)" />
          </linearGradient>
          <linearGradient id="waveGrad2" x1="0" y1="0" x2="1440" y2="0" gradientUnits="userSpaceOnUse">
            <stop offset="0%" stopColor="rgba(32,188,235,0)" />
            <stop offset="60%" stopColor="rgba(89,197,255,0.4)" />
            <stop offset="100%" stopColor="rgba(32,188,235,0)" />
          </linearGradient>
        </defs>
      </svg>
    </div>
  );
}
