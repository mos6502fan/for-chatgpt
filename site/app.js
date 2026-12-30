const projects=[
{title:"Maze Lab",icon:"🧩",category:"Browser",description:"Generate perfect mazes with randomized depth-first search.",url:"maze-lab/",tag:"JAVASCRIPT · CANVAS"},
{title:"Bytebeat Lab",icon:"🎛️",category:"Browser",description:"Turn bitwise formulas into algorithmic audio in your browser.",url:"bytebeat/",tag:"JAVASCRIPT · WEB AUDIO"},
{title:"PixelForge",icon:"🎨",category:"Creative",description:"Draw pixel art on a tiny canvas and export your creation as PNG.",url:"pixelforge/",tag:"JAVASCRIPT · CANVAS"},
{title:"Orbitarium",icon:"🪐",category:"Simulation",description:"A little N-body-inspired orbital motion toy with adjustable speed.",url:"orbitarium/",tag:"JAVASCRIPT · CANVAS"},
{title:"TypeSprint",icon:"⌨️",category:"Games",description:"A 30-second typing challenge with WPM and accuracy stats.",url:"typesprint/",tag:"JAVASCRIPT"},
{title:"TinyOS Lab",icon:"🖥️",category:"Systems",description:"Host-side OS simulator with a page allocator and kernel monitor.",url:"projects/tinyos/",tag:"C++20"},
{title:"hexview",icon:"🔬",category:"Tools",description:"Inspect binary files in hexadecimal and ASCII.",url:"projects/hexview/",tag:"C++20"},
{title:"Brainfuck",icon:"🧠",category:"Languages",description:"A bounded interpreter for the tiny esoteric language.",url:"projects/brainfuck/",tag:"C++20"},
{title:"Game of Life",icon:"🧬",category:"Simulation",description:"Conway's cellular automaton in a compact terminal grid.",url:"projects/life/",tag:"C++20"},
{title:"jsonfmt",icon:"{ }",category:"Tools",description:"Validate and pretty-print JSON with optional key sorting.",url:"projects/jsonfmt/",tag:"PYTHON"},
{title:"dupefind",icon:"🗂️",category:"Tools",description:"Find identical files using SHA-256. Never deletes anything.",url:"projects/dupefind/",tag:"PYTHON"},
{title:"tinyserve",icon:"🌐",category:"Tools",description:"A tiny static-file server using Go's standard library.",url:"projects/tinyserve/",tag:"GO"},
{title:"wordfreq",icon:"📊",category:"Languages",description:"Count and rank words with a dependency-free Rust CLI.",url:"projects/wordfreq/",tag:"RUST"}];
const categories=["All",...new Set(projects.map(p=>p.category))],filters=document.querySelector("#filters"),grid=document.querySelector("#grid");let active="All";
categories.forEach(name=>{const b=document.createElement("button");b.textContent=name;b.onclick=()=>{active=name;render()};filters.append(b)});
function render(){filters.querySelectorAll("button").forEach(b=>b.classList.toggle("active",b.textContent===active));const visible=projects.filter(p=>active==="All"||p.category===active);document.querySelector("#count").textContent=visible.length+" PROJECTS";grid.replaceChildren();visible.forEach(p=>{const a=document.createElement("a");a.className="card";a.href=p.url;a.innerHTML='<span class="icon"></span><h3></h3><p></p><small></small>';a.querySelector(".icon").textContent=p.icon;a.querySelector("h3").textContent=p.title;a.querySelector("p").textContent=p.description;a.querySelector("small").textContent=p.tag;grid.append(a)})}render();