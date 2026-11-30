#!/bin/bash
# Builds statement PDFs (English + Persian) from the markdown sources with pandoc + headless Chromium.
set -e
cd "$(dirname "$0")"
for lang in en fa; do
	src=index.md; [ $lang = fa ] && src=index-fa.md
	dir=ltr; [ $lang = fa ] && dir=rtl
	pandoc "$src" -f markdown -t html5 -s --metadata pagetitle="Picky Editor" -c style.css -o "statement-$lang.html"
	sed -i "s|<body>|<body dir=\"$dir\">|" "statement-$lang.html"
	if [ $lang = en ]; then lim='Time limit: 1.5 s &nbsp;·&nbsp; Memory limit: 256 MiB'; else lim='محدودیت زمان: ۱٫۵ ثانیه &nbsp;·&nbsp; محدودیت حافظه: ۲۵۶ مگابایت'; fi
	perl -0pi -e "s|(</h1>)|\$1\n<div class=\"limits\">$lim</div>|" "statement-$lang.html"
done
node -e '
const {chromium}=require("playwright");
(async()=>{const b=await chromium.launch();const p=await b.newPage();
for(const l of ["en","fa"]){await p.goto("file://"+process.cwd()+"/statement-"+l+".html");await p.evaluate(()=>document.fonts.ready);
await p.pdf({path:"statement-"+l+".pdf",format:"A4",margin:{top:"18mm",bottom:"18mm",left:"16mm",right:"16mm"},printBackground:true});}
await b.close();})();'
rm -f statement-en.html statement-fa.html
ls -la statement-*.pdf
