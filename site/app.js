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
{title:"wordfreq",icon:"📊",category:"Languages",description:"Count and rank words with a dependency-free Rust CLI.",url:"projects/wordfreq/",tag:"RUST"}
];

const month=new Date().getMonth();
const season=month>=2&&month<=4?"spring":month>=5&&month<=7?"summer":month>=8&&month<=10?"autumn":"winter";
const seasonNames={winter:"WINTER EDITION",spring:"SPRING EDITION",summer:"SUMMER EDITION",autumn:"AUTUMN EDITION"};
const particleSets={winter:["❄","✧","·","❅"],spring:["✿","✧","·","❀"],summer:["✦","·","✧","☼"],autumn:["✦","·","❧","✧"]};
document.body.dataset.season=season;
document.querySelector("#season-label").textContent=seasonNames[season];
document.querySelector("#season-date").textContent=new Intl.DateTimeFormat("en",{month:"long",day:"numeric"}).format(new Date()).toUpperCase();
document.querySelector('meta[name="theme-color"]').content=getComputedStyle(document.body).getPropertyValue("--bg").trim();
const particles=document.querySelector("#season-particles");
if(!matchMedia("(prefers-reduced-motion: reduce)").matches){
  for(let i=0;i<24;i++){
    const p=document.createElement("span");p.className="particle";p.textContent=particleSets[season][i%particleSets[season].length];
    p.style.setProperty("--x",Math.round((i*37+11)%100)+"%");
    p.style.setProperty("--o",String(.18+(i%4)*.08));
    p.style.setProperty("--s",(10+(i%4)*5)+"px");
    p.style.setProperty("--d",(13+(i%8)*3)+"s");
    p.style.setProperty("--delay",(-((i*7)%28))+"s");
    p.style.setProperty("--sway",((i%2?1:-1)*(18+(i%5)*10))+"px");
    particles.append(p);
  }
}
const categories=["All",...new Set(projects.map(p=>p.category))];
const filters=document.querySelector("#filters"),grid=document.querySelector("#grid");
let active="All";
categories.forEach(name=>{const b=document.createElement("button");b.type="button";b.textContent=name;b.setAttribute("aria-pressed",String(name==="All"));b.onclick=()=>{active=name;render()};filters.append(b)});
function render(){
  filters.querySelectorAll("button").forEach(b=>{const selected=b.textContent===active;b.classList.toggle("active",selected);b.setAttribute("aria-pressed",String(selected))});
  const visible=projects.filter(p=>active==="All"||p.category===active);
  document.querySelector("#count").textContent=String(visible.length).padStart(2,"0");
  grid.replaceChildren();
  visible.forEach(p=>{
    const a=document.createElement("a");a.className="card";a.href=p.url;
    const icon=document.createElement("span");icon.className="icon";icon.textContent=p.icon;
    const title=document.createElement("h3");title.textContent=p.title;
    const description=document.createElement("p");description.textContent=p.description;
    const tag=document.createElement("small");tag.textContent=p.tag;
    a.append(icon,title,description,tag);grid.append(a);
  });
}
render();