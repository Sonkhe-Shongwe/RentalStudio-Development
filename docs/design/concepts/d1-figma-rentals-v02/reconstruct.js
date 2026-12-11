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
if(light){const nav=frame(f,"Horizontal navigation",0,32,W,64,c.shell,c.line);tx(nav,"Brand","RENTinMOTION",24,12,22,c.ink,0);tx(nav,"Tagline","PRECISION IN EVERY MILE",26,39,9,c.muted,4);["Overview","Vehicles","Rentals","SQLite Lab"].forEach((s,i)=>{const xx=300+i*114;tx(nav,s,s,xx,23,13,i===2?c.accent:c.nav,4);if(i===2)rect(nav,"Selected",xx,57,66,3,c.accent,1)});action(nav,"New rental","+ New rental",W-172,11,148,c.accent,c.on)}
else {const nav=frame(f,"Navigation rail",0,32,rail,H-32,c.shell);const mini=dark||compact;tx(nav,"Brand",mini?"R/M":"RENTinMOTION",mini?21:22,22,mini?24:23,mini?c.navActive:"#F0F5EE",0);if(!mini)tx(nav,"Tagline","PRECISION IN EVERY MILE",23,52,9,c.nav,4);[["Overview","layout-grid"],["Vehicles","car-front"],["Rentals","clipboard-list"],["SQLite Lab","database"]].forEach(([s,i],j)=>{const a=frame(nav,s,10,92+j*61,rail-20,50,j===2?(dark?"#24372B":"#30493B"):null,null,8);icon(a,i,mini?23:12,mini?7:15,j===2?c.navActive:c.nav);const t=tx(a,"Label",s,mini?0:42,mini?30:15,mini?9:13,j===2?c.navActive:c.nav,4);if(mini)t.x=(a.width-t.width)/2;});const ss=tx(nav,"Fictional session",mini?"DEMO":"Fictional session",0,H-100,10,c.nav,4);ss.x=(rail-ss.width)/2;const bar=frame(f,"Workspace toolbar",rail,32,W-rail,56,c.bg);tx(bar,"Breadcrumb","WORKSPACE  /  RENTALS",26,22,11,c.muted,4);action(bar,"New rental","+ New rental",W-rail-172,7,148,c.accent,c.on)}
const footer=frame(f,"Status strip",rail,H-28,W-rail,28,c.surface,c.line);tx(footer,"Session disclaimer","FICTIONAL DEMO  /  Static concept  /  No transactions",20,7,10,c.muted,3);tx(footer,"Direction",name.toUpperCase()+"  /  D1 v0.2",W-rail-160,7,10,c.muted,4)}

function panel(p,name,x,y,w,h,c){return frame(p,name,x,y,w,h,c.surface,c.line,12)}
function row(p,name,value,x,y,w,c){tx(p,name,name,x,y,12,c.muted,3);const t=tx(p,name+" value",value,0,y,13,c.ink,4);t.x=x+w-t.width;}
function rule(p,y,w,c){rect(p,"Divider",20,y,w-40,1,c.line)}
function disabled(p,name,label,x,y,w,c){return action(p,name,label,x,y,w,c.soft,c.muted)}
function field(p,label,val,x,y,w,c){tx(p,label,label,x,y,11,c.muted,4);const a=frame(p,label+" field",x,y+19,w,42,c.bg,c.line,7);tx(a,"Value",val,12,11,14,c.ink,3)}
function build(name,mode,W,H,i){
const c=palettes[name],light=name==="Precision",dark=name==="Obsidian",compact=W<1400;
const rail=light?0:dark||compact?88:218,X=rail+24,C=W-X-24,top=light?114:99;
const key=name.toLowerCase()+"-"+mode+"-"+W;
const f=frame(p,"D1 v0.2 | "+name+" | "+mode+" | "+W+"×"+H,startX+(i%3)*1600,baseY+Math.floor(i/3)*1000,W,H,c.bg);
roots.push({name,mode,W,H,id:f.id,key});shell(f,name,W,H,c,rail,compact);
tx(f,"Section label","RENTAL OPERATIONS  /  03",X,top,10,c.muted,4);
tx(f,"Title",mode==="register"?"Rental register":mode==="booking"?"New rental":mode==="return-review"?"Review return":"Booking outcome states",X,top+18,32,c.ink,0);
tx(f,"Subtitle",mode==="register"?"2 fictional contracts  •  1 active  •  1 returned":mode==="booking"?"Review the quote before confirming the rental.":mode==="return-review"?"Review the selected contract before recording a return.":"Separate outdated quote, failed write and committed receipt.",X,top+61,13,c.muted,3);
const y=top+94,end=H-44,B=end-y;
if(mode==="register"){
const bar=panel(f,"Query controls",X,y,C,54,c);const a=frame(bar,"Search",8,6,Math.min(380,C-420),42,c.bg,c.line,8);tx(a,"Search placeholder","Search rental ID or vehicle ID",12,12,13,c.muted);
const sw=a.width;outline(bar,"Status filter","All statuses  ▾",sw+16,6,132,c);outline(bar,"Sort","ID ↑",sw+156,6,80,c);
const status=tx(bar,"Count","2 matching contracts",0,20,12,c.muted);status.x=C-status.width-18;
const yy=y+68,h=end-yy,side=compact?330:370,m=C-side-16;
const list=panel(f,"Register",X,yy,m,h,c);const ins=panel(f,"Contract inspector",X+m+16,yy,side,h,c);
tx(list,"Title","Contracts",20,16,20,c.ink,1);tx(list,"Pinned date","AS OF 13 NOV 2026",m-148,22,10,c.muted,4);
const xs=[20,Math.round(m*.15),Math.round(m*.51),Math.round(m*.76)];
const hd=frame(list,"Table header",10,49,m-20,39,c.soft,null,7);["ID","Vehicle / Customer","Booked value","Status"].forEach((v,j)=>tx(hd,"Column "+v,v,xs[j]-10,13,11,c.muted,4));
const rr=[["R001","Ford Ranger · C002","Demo Customer A","R1,400.00","30 Oct 2026","Overdue"],["R002","Toyota Corolla · C001","Demo Customer B","R900.00","22 Oct 2026","Returned"]];
rr.forEach((r,j)=>{const q=frame(list,"Contract "+r[0],10,95+j*75,m-20,68,j===0?c.soft:null,j===0?c.accent:c.line,7);tx(q,"ID",r[0],xs[0]-10,15,14,c.ink,4);tx(q,"Vehicle",r[1],xs[1]-10,12,14,c.ink,4);tx(q,"Customer",r[2],xs[1]-10,37,11,c.muted);tx(q,"Amount",r[3],xs[2]-10,12,14,c.ink,4);tx(q,"Expected date",r[4],xs[2]-10,37,11,c.muted);tx(q,"Status",r[5],xs[3]-10,14,12,j===0?c.warning:c.ink,4)});
tx(list,"Value definition","Booked amounts are not payments or recognized revenue.",20,h-24,11,c.muted);
tx(ins,"Label","SELECTED CONTRACT  /  R001",20,16,11,c.muted,4);
tx(ins,"Overdue","14 days overdue",20,39,compact?25:32,c.warning,0);tx(ins,"Vehicle","Ford Ranger · C002",20,compact?77:84,20,c.ink,1);
tx(ins,"Customer","Demo Customer A",20,compact?104:114,13,c.muted);
const detailY=compact?132:148,step=compact?26:39;const data=[["Start date","28 Oct 2026"],["Expected return","30 Oct 2026"],["Actual return","Not returned"],["Booked duration","2 days"],["Booked value","R1,400.00"]];
data.forEach(([l,v],j)=>row(ins,l,v,20,detailY+j*step,side-40,c));
const ay=h-105;action(ins,"Review return","Review return  ›",20,ay,side-40,c.accent,c.on);
disabled(ins,"Archive disabled","Archive • locked",20,ay+49,(side-46)/2,c);disabled(ins,"Delete disabled","Delete • locked",20+(side-46)/2+6,ay+49,(side-46)/2,c);
}else if(mode==="booking"){
const side=dark?410:light?430:390,m=C-side-20;
const form=panel(f,"Rental details",X,y,m,B,c);const quote=panel(f,"Reviewed quote",X+m+20,y,side,B,c);
tx(form,"Section","01  /  VEHICLE",24,21,11,c.muted,4);tx(form,"Vehicle","Toyota Corolla",24,45,31,c.ink,0);tx(form,"Vehicle ID","C001  •  Available  •  Car / 4 doors",24,87,13,c.accent,4);
outline(form,"Change vehicle","Change vehicle",m-170,45,146,c);
rule(form,119,m,c);tx(form,"Section","02  /  FICTIONAL CUSTOMER",24,136,11,c.muted,4);
let fw=(m-64)/2;field(form,"Customer name","Demo Customer C",24,166,fw,c);field(form,"Contact number","0000000000",40+fw,166,fw,c);
rule(form,251,m,c);tx(form,"Section","03  /  RENTAL PERIOD",24,269,11,c.muted,4);
field(form,"Start date (comparison day)","13 Nov 2026",24,298,fw,c);field(form,"Duration (1–365 days)","2",40+fw,298,fw,c);
tx(form,"Expected return","Expected return: 15 Nov 2026",24,380,16,c.ink,4);tx(form,"Date policy","Start date is fixed to the session day.",24,407,12,c.muted);
outline(form,"Refresh quote","Refresh quote",24,B-62,156,c);
tx(quote,"Label","LIVE QUOTE  /  NOT A PAYMENT",24,22,11,c.muted,4);
tx(quote,"Total","R900.00",24,54,53,c.ink,5);tx(quote,"Calculation","R450.00 × 2 days",24,125,15,c.muted);
rule(quote,162,side,c);row(quote,"Vehicle","C001",24,185,side-48,c);row(quote,"Expected return","15 Nov 2026",24,226,side-48,c);row(quote,"Status","Review required",24,267,side-48,c);
tx(quote,"Confirm rule","Availability and quote must be revalidated.",24,319,12,c.muted);
action(quote,"Confirm rental","Confirm rental  ›",24,B-113,side-48,c.accent,c.on);outline(quote,"Cancel","Cancel",24,B-61,side-48,c);
}else if(mode==="return-review"){
const side=dark?405:light?430:390,m=C-side-20;
const a=panel(f,"Contract review",X,y,m,B,c);const q=panel(f,"Return confirmation",X+m+20,y,side,B,c);
tx(a,"Eyebrow","ACTIVE CONTRACT  /  R001",24,24,12,c.muted,4);tx(a,"Vehicle","Ford Ranger",24,53,40,c.ink,0);tx(a,"ID","C002  •  Demo Customer A",24,107,15,c.muted);const alert=frame(a,"Overdue alert",24,146,m-48,82,c.soft,c.line,9);tx(alert,"Days","14 days overdue",18,16,25,c.warning,0);tx(alert,"Expected","Expected 30 Oct 2026",18,49,13,c.muted);
[["Start date","28 Oct 2026"],["Booked duration","2 days"],["Booked amount","R1,400.00"],["Current state","Active / overdue"]].forEach(([l,v],j)=>{row(a,l,v,24,255+j*43,m-48,c);rule(a,282+j*43,m,c)});
tx(a,"Amount definition","Original booked amount is not a payment receipt.",24,B-40,12,c.muted);
tx(q,"Title","Confirm return",24,24,26,c.ink,0);field(q,"Actual return (comparison day)","13 Nov 2026",24,91,side-48,c);
tx(q,"Effect heading","After a successful write",24,181,16,c.ink,4);tx(q,"Effect 1","• Contract marked returned",24,216,14,c.ink);tx(q,"Effect 2","• Vehicle C002 becomes available",24,248,14,c.ink);tx(q,"Effect 3","• Original booked amount retained",24,280,14,c.ink);
tx(q,"Failure safeguard","Failed write leaves the rental active.",24,330,12,c.muted);tx(q,"Revalidation","Revalidate selection before confirmation.",24,354,12,c.muted);
action(q,"Confirm return","Confirm return",24,B-113,side-48,c.accent,c.on);outline(q,"Cancel return","Cancel",24,B-61,side-48,c);
}else{
const gap=16,w=(C-2*gap)/3;
const states=[{title:"Quote outdated",label:"01  /  STALE QUOTE",tone:c.warning,head:"Review again",sub:["The previous quote is no longer valid.","Check current availability and price.","No contract has been created."],act:"Refresh quote",disabled:"Confirm • locked"},{title:"Write failed",label:"02  /  SAVE FAILURE",tone:c.warning,head:"Not saved",sub:["The rental could not be committed.","No successful receipt is available.","Revalidate before another attempt."],act:"Review quote",disabled:"No receipt"},{title:"Committed receipt",label:"03  /  SUCCESS EXAMPLE",tone:c.accent,head:"Rental confirmed",sub:["Illustrative post-commit example.","C001 • 2 days • R900.00","Expected return: 15 Nov 2026."],act:"View rental register",disabled:"Not a payment receipt"}];
states.forEach((v,j)=>{const a=panel(f,v.title,X+j*(w+gap),y,w,B,c);tx(a,"State label",v.label,20,22,11,v.tone,4);tx(a,"State heading",v.head,20,55,25,c.ink,0);rect(a,"State marker",20,108,w-40,3,v.tone,1);v.sub.forEach((s,t)=>tx(a,"Explanation "+t,s,20,137+t*31,12,c.muted));tx(a,"Gate",j===2?"Only after verified persistence":"No successful booking claimed",20,260,13,c.ink,4);action(a,"Primary",v.act,20,B-113,w-40,c.accent,c.on);disabled(a,"Secondary",v.disabled,20,B-61,w-40,c);});
}
}
for(const [j,[mode,W,H]] of [["register",1500,860],["register",1280,720],["booking",1500,860],["return-review",1500,860],["booking-states",1500,860]].entries())for(const [i,name] of Object.keys(palettes).entries())build(name,mode,W,H,j*3+i);
return {roots,createdNodeIds:ids,nodeCount:ids.length};
