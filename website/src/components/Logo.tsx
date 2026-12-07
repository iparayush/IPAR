export function Logo({ className = "w-8 h-8" }: { className?: string }) {
  return (
    <svg
      className={className}
      viewBox="0 0 36 36"
      fill="none"
      xmlns="http://www.w3.org/2000/svg"
      aria-hidden="true"
    >
      <rect
        x="1.5"
        y="1.5"
        width="33"
        height="33"
        rx="8"
        fill="#0B1427"
        stroke="rgba(0, 217, 255, 0.5)"
        strokeWidth="1.5"
      />
      <rect x="8" y="9" width="4" height="18" rx="2" fill="#20BCEB" />
      <rect x="15" y="9" width="5.5" height="9" rx="2.75" fill="#00D9FF" />
      <rect x="23" y="9" width="5" height="5" rx="2.5" fill="#FFD84D" />
      <rect x="15" y="21" width="13" height="6" rx="3" fill="rgba(32, 188, 235, 0.25)" stroke="#20BCEB" strokeWidth="1.2" />
    </svg>
  );
}
