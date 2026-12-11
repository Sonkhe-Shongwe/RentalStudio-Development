const icons={"layout-grid":"<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"24\" height=\"24\" viewBox=\"0 0 24 24\" fill=\"none\" stroke=\"#F7FAF9\" stroke-width=\"2\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><rect width=\"7\" height=\"7\" x=\"3\" y=\"3\" rx=\"1\" /><rect width=\"7\" height=\"7\" x=\"14\" y=\"3\" rx=\"1\" /><rect width=\"7\" height=\"7\" x=\"14\" y=\"14\" rx=\"1\" /><rect width=\"7\" height=\"7\" x=\"3\" y=\"14\" rx=\"1\" /></svg>\n","car-front":"<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"24\" height=\"24\" viewBox=\"0 0 24 24\" fill=\"none\" stroke=\"#F7FAF9\" stroke-width=\"2\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"m21 8-2 2-1.5-3.7A2 2 0 0 0 15.646 5H8.4a2 2 0 0 0-1.903 1.257L5 10 3 8\" /><path d=\"M7 14h.01\" /><path d=\"M17 14h.01\" /><rect width=\"18\" height=\"8\" x=\"3\" y=\"10\" rx=\"2\" /><path d=\"M5 18v2\" /><path d=\"M19 18v2\" /></svg>\n","clipboard-list":"<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"24\" height=\"24\" viewBox=\"0 0 24 24\" fill=\"none\" stroke=\"#F7FAF9\" stroke-width=\"2\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><rect width=\"8\" height=\"4\" x=\"8\" y=\"2\" rx=\"1\" ry=\"1\" /><path d=\"M16 4h2a2 2 0 0 1 2 2v14a2 2 0 0 1-2 2H6a2 2 0 0 1-2-2V6a2 2 0 0 1 2-2h2\" /><path d=\"M12 11h4\" /><path d=\"M12 16h4\" /><path d=\"M8 11h.01\" /><path d=\"M8 16h.01\" /></svg>\n","database":"<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"24\" height=\"24\" viewBox=\"0 0 24 24\" fill=\"none\" stroke=\"#F7FAF9\" stroke-width=\"2\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><ellipse cx=\"12\" cy=\"5\" rx=\"9\" ry=\"3\" /><path d=\"M3 5V19A9 3 0 0 0 21 19V5\" /><path d=\"M3 12A9 3 0 0 0 21 12\" /></svg>\n","plus":"<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"24\" height=\"24\" viewBox=\"0 0 24 24\" fill=\"none\" stroke=\"#F7FAF9\" stroke-width=\"2\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"M5 12h14\" /><path d=\"M12 5v14\" /></svg>\n","chevron-right":"<svg\n  xmlns=\"http://www.w3.org/2000/svg\"\n  width=\"24\"\n  height=\"24\"\n  viewBox=\"0 0 24 24\"\n  fill=\"none\"\n  stroke=\"#F7FAF9\"\n  stroke-width=\"2\"\n  stroke-linecap=\"round\"\n  stroke-linejoin=\"round\"\n>\n  <path d=\"m9 18 6-6-6-6\" />\n</svg>\n","circle-check":"<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"24\" height=\"24\" viewBox=\"0 0 24 24\" fill=\"none\" stroke=\"#F7FAF9\" stroke-width=\"2\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><circle cx=\"12\" cy=\"12\" r=\"10\" /><path d=\"m16 9-5.5 5.5L8 12\" /></svg>\n"};
const p=figma.currentPage;
const required=[{family:"Manrope",style:"ExtraBold"},{family:"Manrope",style:"SemiBold"},{family:"Inter",style:"Regular"},{family:"Inter",style:"Medium"},{family:"Inter",style:"Semi Bold"},{family:"Space Grotesk",style:"Medium"}];
await Promise.all(required.map(f=>figma.loadFontAsync(f)));
const ids=[],roots=[];
const paint=h=>({type:"SOLID",color:{r:parseInt(h.slice(1,3),16)/255,g:parseInt(h.slice(3,5),16)/255,b:parseInt(h.slice(5,7),16)/255}});
const track=n=>{ids.push(n.id);return n};
function frame(parent,name,x,y,w,h,bg=null,border=null,r=0){const n=track(figma.createFrame());n.name=name;n.resize(w,h);n.fills=bg?[paint(bg)]:[];if(border){n.strokes=[paint(border)];n.strokeWeight=1;}n.cornerRadius=r;parent.appendChild(n);n.x=x;n.y=y;n.clipsContent=true;return n}
function rect(parent,name,x,y,w,h,bg,r=0){const n=track(figma.createRectangle());n.name=name;n.resize(w,h);n.fills=[paint(bg)];n.cornerRadius=r;parent.appendChild(n);n.x=x;n.y=y;return n}
function tx(parent,name,value,x,y,size,color,font=2){const n=track(figma.createText());n.name=name;n.fontName=required[font];n.fontSize=size;n.characters=value;n.fills=[paint(color)];parent.appendChild(n);n.x=x;n.y=y;return n}
function icon(parent,n,x,y,color){let s=icons[n];s=s.replace(/stroke="(?!none")[^"]+"/g,'stroke="'+color+'"');const i=figma.createNodeFromSvg(s);i.name=n;const walk=a=>{ids.push(a.id);if("children" in a)a.children.forEach(walk)};walk(i);parent.appendChild(i);i.resize(20,20);i.x=x;i.y=y;return i}
function action(parent,name,label,x,y,w,bg,fg){const n=frame(parent,name,x,y,w,42,bg,null,8);n.layoutMode="HORIZONTAL";n.primaryAxisAlignItems="CENTER";n.counterAxisAlignItems="CENTER";n.primaryAxisSizingMode="FIXED";n.counterAxisSizingMode="FIXED";tx(n,"Label",label,0,0,13,fg,4);return n}
const palettes={
Obsidian:{bg:"#101418",shell:"#0B0F13",surface:"#171E23",soft:"#212B30",line:"#2D393F",ink:"#F1F5F3",muted:"#A2B2B2",accent:"#B8F78C",on:"#122018",warning:"#FFC299",nav:"#B3C2C2",navActive:"#E3F8D4"},
Precision:{bg:"#F4F5F2",shell:"#FFFFFF",surface:"#FFFFFF",soft:"#E8EEEA",line:"#D3DCD6",ink:"#182B25",muted:"#53665D",accent:"#21664A",on:"#FFFFFF",warning:"#A43F23",nav:"#52645C",navActive:"#21664A"},
Atelier:{bg:"#F3EFE6",shell:"#182D28",surface:"#FFFDF7",soft:"#E8E4D8",line:"#D7D0C3",ink:"#24322B",muted:"#5C6A60",accent:"#226E50",on:"#FFFFFF",warning:"#963D28",nav:"#C1D0C5",navActive:"#E2F5D5"}
};

const records=[["C001","Toyota Corolla","450.00","Available","assets/toyota_corolla.jpg"],["C002","Ford Ranger","700.00","Rented","assets/ford_ranger.jpg"],["C003","Hyundai i20","400.00","Available","assets/hyundai_i20.jpg"],["C004","Suzuki Swift","350.00","Available","assets/portfolio/suzuki_swift.jpg"],["C005","Kia Picanto","310.00","Available","assets/portfolio/kia_picanto.jpg"],["C006","Toyota Hilux","850.00","Available","assets/portfolio/toyota_hilux.jpg"]];
const slots=[];
const baseY=Math.max(0,...p.children.map(n=>n.y+n.height))+140;
const startX=Math.min(...p.children.map(n=>n.x));
function outline(parent,name,label,x,y,w,c,active=false){const a=action(parent,name,label,x,y,w,active?c.accent:c.surface,active?c.on:c.ink);if(!active){a.strokes=[paint(c.line)];a.strokeWeight=1}return a}
function vehicleSlot(parent,x,y,w,h,c,record,frameKey,role){
  const n=frame(parent,"Reference slot • "+record[0],x,y,w,h,c.soft,null,8);
  slots.push({frame:frameKey,role,nodeId:n.id,vehicle:record[0],source:record[4]});
  const glyph=icon(n,"car-front",Math.round(w/2)-20,Math.round(h/2)-34,c.muted);glyph.resize(40,40);
  const label=tx(n,"Image disclosure","Reference photo pending",0,Math.round(h/2)+15,11,c.muted,3);label.x=(w-label.width)/2;
  return n
}
function shell(f,name,W,H,c,rail,compact){const light=name==="Precision",dark=name==="Obsidian";const chrome=frame(f,"Native chrome",0,0,W,32,c.shell);tx(chrome,"Application name","RENTinMOTION  /  Fleet operations",18,7,12,c.nav,3);tx(chrome,"Native window controls","−      □      ×",W-100,6,14,c.nav);
if(light){const nav=frame(f,"Horizontal navigation",0,32,W,64,c.shell,c.line);tx(nav,"Brand","RENTinMOTION",24,12,22,c.ink,0);tx(nav,"Tagline","PRECISION IN EVERY MILE",26,39,9,c.muted,4);["Overview","Vehicles","Rentals","SQLite Lab"].forEach((s,i)=>{const xx=300+i*114;tx(nav,s,s,xx,23,13,i===1?c.accent:c.nav,4);if(i===1)rect(nav,"Selected",xx,57,66,3,c.accent,1)});action(nav,"New rental","+ New rental",W-172,11,148,c.accent,c.on)}
else {const nav=frame(f,"Navigation rail",0,32,rail,H-32,c.shell);const mini=dark||compact;tx(nav,"Brand",mini?"R/M":"RENTinMOTION",mini?21:22,22,mini?24:23,mini?c.navActive:"#F0F5EE",0);if(!mini)tx(nav,"Tagline","PRECISION IN EVERY MILE",23,52,9,c.nav,4);[["Overview","layout-grid"],["Vehicles","car-front"],["Rentals","clipboard-list"],["SQLite Lab","database"]].forEach(([s,i],j)=>{const a=frame(nav,s,10,92+j*61,rail-20,50,j===1?(dark?"#24372B":"#30493B"):null,null,8);icon(a,i,mini?23:12,mini?7:15,j===1?c.navActive:c.nav);const t=tx(a,"Label",s,mini?0:42,mini?30:15,mini?9:13,j===1?c.navActive:c.nav,4);if(mini)t.x=(a.width-t.width)/2;});const ss=tx(nav,"Fictional session",mini?"DEMO":"Fictional session",0,H-100,10,c.nav,4);ss.x=(rail-ss.width)/2;const bar=frame(f,"Workspace toolbar",rail,32,W-rail,56,c.bg);tx(bar,"Breadcrumb","WORKSPACE  /  VEHICLES",26,22,11,c.muted,4);action(bar,"New rental","+ New rental",W-rail-172,7,148,c.accent,c.on)}
const footer=frame(f,"Status strip",rail,H-28,W-rail,28,c.surface,c.line);tx(footer,"Session disclaimer","FICTIONAL DEMO  /  Static concept  /  No transactions",20,7,10,c.muted,3);tx(footer,"Direction",name.toUpperCase()+"  /  D1 v0.2",W-rail-160,7,10,c.muted,4)}
function render(name,mode,W,H,selected,index){
const c=palettes[name],light=name==="Precision",dark=name==="Obsidian",compact=W<1400;
const rail=light?0:dark||compact?88:218;const X=rail+24,C=W-X-24,top=light?114:99;
const key=name.toLowerCase()+"-"+mode+"-"+W+(selected?"-selected":"-unselected");
const f=frame(p,"D1 v0.2 | "+name+" | Fleet "+mode+" | "+W+"×"+H+" | "+(selected?"Selected":"Unselected"),startX+(index%3)*1600,baseY+Math.floor(index/3)*1000,W,H,c.bg);roots.push({name,mode,W,H,selected,id:f.id,key});shell(f,name,W,H,c,rail,compact);
tx(f,"Section label","FLEET MANAGEMENT  /  02",X,top,10,c.muted,4);
tx(f,"Page title",mode==="gallery"?"Vehicle collection":"Fleet register",X,top+18,32,c.ink,0);
tx(f,"Dataset summary","131 vehicles  •  130 available  •  1 rented",X,top+61,13,c.muted,3);
outline(f,"Add vehicle","+ Add vehicle",X+C-140,top+25,140,c,true);
const barY=top+92;
const bar=frame(f,"Fleet query and view controls",X,barY,C,54,c.surface,c.line,10);
const sw=Math.min(330,C-590);const search=frame(bar,"Search field",8,6,sw,42,c.bg,c.line,7);tx(search,"Search","Search ID, make or model",13,12,13,c.muted);
outline(bar,"Vehicle type filter","All types  ▾",sw+16,6,102,c);outline(bar,"Availability filter","All statuses  ▾",sw+126,6,118,c);outline(bar,"Sort","ID ↑",sw+252,6,74,c);
outline(bar,"Gallery view","Gallery",C-172,6,78,c,mode==="gallery");outline(bar,"Table view","Table",C-86,6,78,c,mode==="table");
const y=barY+68,end=H-44,bodyH=end-y,side=compact?292:dark?340:light?348:332;const main=C-side-16;const list=frame(f,"Vehicle results",X,y,main,bodyH,c.surface,c.line,12);const inspect=frame(f,"Vehicle inspector",X+main+16,y,side,bodyH,c.surface,c.line,12);
const sc=selected?records[0]:null;
tx(list,"Results title",mode==="gallery"?"Collection":"All vehicles",18,16,19,c.ink,1);tx(list,"Visible record count","Showing 6 of 131",main-122,21,11,c.muted,3);
if(mode==="gallery"){
const cols=compact?2:dark?3:2, rows=compact?2:dark?2:3, visible=cols*rows;
const gap=12,cw=(main-36-(cols-1)*gap)/cols,ch=(bodyH-76-(rows-1)*gap)/rows;
records.slice(0,visible).forEach((v,i)=>{const xx=18+(i%cols)*(cw+gap),yy=49+Math.floor(i/cols)*(ch+gap);const isSel=!!sc&&v[0]===sc[0];const card=frame(list,"Vehicle "+v[0]+(isSel?" / Selected":""),xx,yy,cw,ch,c.bg,isSel?c.accent:c.line,10);if(isSel)card.strokeWeight=2;const imgH=Math.max(52,ch-85);
if(!compact&&rows===3){const iw=Math.max(85,cw*.42);vehicleSlot(card,8,8,iw-10,ch-16,c,v,key,"gallery");const xx=iw+6;tx(card,"ID",v[0],xx,10,10,c.muted,4);tx(card,"Model",v[1],xx,28,16,c.ink,1);tx(card,"Rate","R"+v[2]+" / day",xx,52,12,c.ink,4);tx(card,"Availability",v[3],xx,ch-23,11,v[3]==="Rented"?c.warning:c.accent,4)}
else {vehicleSlot(card,8,8,cw-16,imgH,c,v,key,"gallery");tx(card,"Model",v[1],12,imgH+15,16,c.ink,1);tx(card,"ID",v[0],12,imgH+38,10,c.muted,4);tx(card,"Daily rate","R"+v[2]+" / day",12,ch-23,12,c.ink,4);const status=tx(card,"Availability",v[3],0,imgH+38,10,v[3]==="Rented"?c.warning:c.accent,4);status.x=cw-status.width-12}
});tx(list,"Scroll hint",visible===4?"Showing first 4 of 131 • scroll for more":"Showing first 6 of 131 • scroll for more",18,bodyH-20,10,c.muted);
if(visible===4){const n=list.children.find(n=>n.name==="Visible record count");if(n?.type==="TEXT"){n.characters="Showing 4 of 131"}}
}else{
const cols=[18,Math.round(main*.14),Math.round(main*.47),Math.round(main*.68),Math.round(main*.84)];
const head=frame(list,"Table header",10,47,main-20,39,c.soft,null,6);
["ID","Vehicle","Rate / day","Type","Status"].forEach((v,i)=>tx(head,"Column "+v,v,cols[i]-10,13,11,c.muted,4));
records.forEach((v,i)=>{let yy=91+i*52;const sel=!!sc&&v[0]===sc[0];const row=frame(list,"Row "+v[0],10,yy,main-20,49,sel?c.soft:null,sel?c.accent:null,6);[v[0],v[1],"R"+v[2],"Car",v[3]].forEach((s,j)=>tx(row,"Cell "+j,s,cols[j]-10,16,j===1?14:12,j===4&&v[3]==="Rented"?c.warning:c.ink,j===0||j===4?4:2));rect(list,"Divider",18,yy+50,main-36,1,c.line)});
tx(list,"Table note","Same filters and canonical vehicle ID as gallery.",18,bodyH-21,11,c.muted);
}
tx(inspect,"Inspector label","VEHICLE INSPECTOR",18,17,11,c.muted,4);
if(sc){
const imgH=compact?84:136;vehicleSlot(inspect,18,43,side-36,imgH,c,sc,key,"inspector");let iy=43+imgH+12;
tx(inspect,"Model",sc[1],18,iy,compact?22:26,c.ink,0);tx(inspect,"ID and status",sc[0]+"  /  Available",18,iy+35,12,c.accent,4);
rect(inspect,"Divider",18,iy+62,side-36,1,c.line);
tx(inspect,"Rate label","DAILY RATE",18,iy+74,10,c.muted,4);tx(inspect,"Rate","R"+sc[2],18,iy+88,compact?28:35,c.ink,5);tx(inspect,"Vehicle details","Car  •  4 doors",18,iy+(compact?124:133),12,c.muted,3);
const by=bodyH-124;action(inspect,"New rental action","Start rental  ›",18,by,side-36,c.accent,c.on);
outline(inspect,"Photo options","Photo options",18,by+50,(side-42)/2,c);outline(inspect,"Remove vehicle","Remove",18+(side-42)/2+6,by+50,(side-42)/2,c);
tx(inspect,"Safety note","Removal requires eligibility and confirmation.",18,bodyH-22,10,c.muted)
}else{
const ic=icon(inspect,"car-front",Math.round(side/2)-26,80,c.muted);ic.resize(52,52);
const heading=tx(inspect,"Empty inspector","No vehicle selected",0,151,21,c.ink,1);heading.x=(side-heading.width)/2;
const line=tx(inspect,"Instruction","Select a row to inspect a vehicle.",0,187,12,c.muted);line.x=(side-line.width)/2;
const a=action(inspect,"Disabled rental","Start rental (disabled)",18,bodyH-124,side-36,c.soft,c.muted);
action(inspect,"Disabled photo","Photo options (disabled)",18,bodyH-74,(side-42)/2,c.soft,c.muted);action(inspect,"Disabled remove","Remove (disabled)",18+(side-42)/2+6,bodyH-74,(side-42)/2,c.soft,c.muted);
tx(inspect,"Disabled explanation","Select an eligible vehicle to enable actions.",18,bodyH-22,10,c.muted)
}
}
for(const [row,[mode,W,H,selected]] of [["gallery",1500,860,true],["gallery",1280,720,true],["table",1500,860,false],["table",1500,860,true]].entries()){for(const [i,name] of Object.keys(palettes).entries())render(name,mode,W,H,selected,row*3+i)}
return {roots,slots,createdNodeIds:ids,nodeCount:ids.length};
