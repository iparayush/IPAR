const fs = require('fs');
const path = require('path');
const { execSync } = require('child_process');

console.log('--- Step 1: Converting BOOK.md to HTML with marked ---');
const markedPath = execSync('which marked || echo ""').toString().trim();
const bookMdPath = path.resolve(__dirname, '../BOOK.md');
const coverImagePath = path.resolve(__dirname, '../docs/book/cover.jpg');
const tempHtmlBodyPath = path.resolve(__dirname, '../build/book_body.html');
const fullHtmlPath = path.resolve(__dirname, '../build/book_printable.html');
const pdfOutputPath = path.resolve(__dirname, '../IPAR_Programming_Language_Book.pdf');

// Ensure build dir
fs.mkdirSync(path.resolve(__dirname, '../build'), { recursive: true });

// Convert MD to HTML body
execSync(`npx -y marked --gfm -i "${bookMdPath}" -o "${tempHtmlBodyPath}"`, { stdio: 'inherit' });

const bodyHtml = fs.readFileSync(tempHtmlBodyPath, 'utf8');
const coverBase64 = fs.readFileSync(coverImagePath).toString('base64');

// Build publication styling
const htmlDocument = `<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<title>IPAR Programming Language: From Beginner to Native Machine Code</title>
<style>
  @page {
    size: A4 portrait;
    margin: 20mm 18mm 20mm 18mm;
    @top-center {
      content: "IPAR Programming Language: From Beginner to Native Machine Code";
      font-family: system-ui, -apple-system, sans-serif;
      font-size: 8pt;
      color: #64748b;
      border-bottom: 1px solid #e2e8f0;
      padding-bottom: 4px;
    }
    @bottom-center {
      content: counter(page);
      font-family: system-ui, -apple-system, sans-serif;
      font-size: 9pt;
      color: #475569;
    }
  }

  @page :first {
    margin: 0;
    @top-center { content: normal; border: none; }
    @bottom-center { content: normal; }
  }

  * {
    box-sizing: border-box;
  }

  body {
    font-family: Georgia, "Times New Roman", serif;
    font-size: 10.5pt;
    line-height: 1.68;
    color: #1a202c;
    background-color: #ffffff;
    margin: 0;
    padding: 0;
  }

  /* Cover Page (Image Page 1) */
  .cover-page {
    page-break-after: always;
    break-after: page;
    width: 210mm;
    height: 297mm;
    margin: 0;
    padding: 0;
    background-color: #050d20;
    display: flex;
    align-items: center;
    justify-content: center;
    overflow: hidden;
  }

  .cover-image {
    width: 100%;
    height: 100%;
    object-fit: contain;
    display: block;
  }

  /* Content typography */
  h1, h2, h3, h4, h5, h6 {
    font-family: 'Inter', sans-serif;
    color: #0f172a;
    font-weight: 700;
    page-break-after: avoid;
    break-after: avoid;
  }

  /* Major section page breaks */
  h1 {
    font-size: 20pt;
    margin-top: 0;
    padding-top: 10px;
    padding-bottom: 10px;
    border-bottom: 2.5px solid #0284c7;
    page-break-before: always;
    break-before: page;
  }

  /* Prevent first page break */
  .content-body > h1:first-child {
    page-break-before: avoid;
    break-before: avoid;
  }

  h2 {
    font-size: 15pt;
    margin-top: 28px;
    margin-bottom: 12px;
    border-bottom: 1px solid #e2e8f0;
    padding-bottom: 6px;
    color: #1e293b;
  }

  h3 {
    font-size: 12pt;
    margin-top: 20px;
    margin-bottom: 8px;
    color: #334155;
  }

  p {
    margin-top: 0;
    margin-bottom: 12px;
    text-align: justify;
  }

  /* Code & Syntax */
  code {
    font-family: 'Fira Code', Menlo, Monaco, monospace;
    font-size: 9pt;
    background-color: #f1f5f9;
    color: #0369a1;
    padding: 2px 5px;
    border-radius: 4px;
    border: 1px solid #e2e8f0;
  }

  pre {
    background-color: #0f172a;
    color: #f8fafc;
    padding: 14px 18px;
    border-radius: 6px;
    overflow-x: auto;
    font-family: 'Fira Code', Menlo, Monaco, monospace;
    font-size: 8.5pt;
    line-height: 1.55;
    margin: 14px 0 18px 0;
    border: 1px solid #1e293b;
    page-break-inside: avoid;
    break-inside: avoid;
  }

  pre code {
    background: transparent;
    color: inherit;
    padding: 0;
    border: none;
    font-size: inherit;
  }

  /* Tables */
  table {
    width: 100%;
    border-collapse: collapse;
    margin: 16px 0 20px 0;
    font-size: 9pt;
    font-family: 'Inter', sans-serif;
    page-break-inside: avoid;
    break-inside: avoid;
  }

  th, td {
    padding: 8px 12px;
    text-align: left;
    border: 1px solid #cbd5e1;
  }

  th {
    background-color: #0f172a;
    color: #ffffff;
    font-weight: 600;
  }

  tr:nth-child(even) td {
    background-color: #f8fafc;
  }

  /* Blockquotes and Notes */
  blockquote {
    margin: 16px 0;
    padding: 12px 18px;
    background-color: #f0fdf4;
    border-left: 4px solid #16a34a;
    color: #166534;
    font-family: 'Inter', sans-serif;
    font-size: 9.5pt;
    border-radius: 0 6px 6px 0;
    page-break-inside: avoid;
    break-inside: avoid;
  }

  blockquote p {
    margin: 0;
  }

  hr {
    border: none;
    border-top: 1px solid #e2e8f0;
    margin: 28px 0;
  }

  ul, ol {
    margin-top: 0;
    margin-bottom: 12px;
    padding-left: 24px;
  }

  li {
    margin-bottom: 4px;
  }
</style>
</head>
<body>

<!-- Cover Page -->
<div class="cover-page">
  <img class="cover-image" src="data:image/jpeg;base64,${coverBase64}" alt="IPAR Programming Language: From Beginner to Native Machine Code Cover">
</div>

<!-- Content Body -->
<div class="content-body" style="padding: 15mm 0;">
${bodyHtml}
</div>

</body>
</html>
`;

fs.writeFileSync(fullHtmlPath, htmlDocument, 'utf8');
console.log('--- Step 2: HTML document generated at:', fullHtmlPath);

console.log('--- Step 3: Rendering PDF via Google Chrome Headless ---');
const chromePath = '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome';
const chromeCmd = `"${chromePath}" --headless --disable-gpu --run-all-compositor-stages-before-draw --print-to-pdf="${pdfOutputPath}" --print-to-pdf-no-header "${fullHtmlPath}"`;

try {
  execSync(chromeCmd, { stdio: 'inherit' });
  const stats = fs.statSync(pdfOutputPath);
  console.log(`\n============================================================`);
  console.log(`SUCCESS! PDF Generated: ${pdfOutputPath}`);
  console.log(`File Size: ${(stats.size / 1024 / 1024).toFixed(2)} MB (${stats.size} bytes)`);
  console.log(`============================================================\n`);
} catch (err) {
  console.error('Error generating PDF:', err.message);
  process.exit(1);
}
