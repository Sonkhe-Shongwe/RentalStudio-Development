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
function shell(f,name,W,H,c,rail,compact,active=0){const light=name==="Precision",dark=name==="Obsidian";const chrome=frame(f,"Native chrome",0,0,W,32,c.shell);tx(chrome,"Application name","RENTinMOTION  /  Fleet operations",18,7,12,c.nav,3);tx(chrome,"Native window controls","−      □      ×",W-100,6,14,c.nav);
if(light){const nav=frame(f,"Horizontal navigation",0,32,W,64,c.shell,c.line);tx(nav,"Brand","RENTinMOTION",24,12,22,c.ink,0);tx(nav,"Tagline","PRECISION IN EVERY MILE",26,39,9,c.muted,4);["Overview","Vehicles","Rentals","SQLite Lab"].forEach((s,i)=>{const xx=300+i*114;tx(nav,s,s,xx,23,13,i===active?c.accent:c.nav,4);if(i===active)rect(nav,"Selected",xx,57,66,3,c.accent,1)});action(nav,"New rental",active===3?"Main rental ↗":"+ New rental",W-172,11,148,c.accent,c.on)}
else {const nav=frame(f,"Navigation rail",0,32,rail,H-32,c.shell);const mini=dark||compact;tx(nav,"Brand",mini?"R/M":"RENTinMOTION",mini?21:22,22,mini?24:23,mini?c.navActive:"#F0F5EE",0);if(!mini)tx(nav,"Tagline","PRECISION IN EVERY MILE",23,52,9,c.nav,4);[["Overview","layout-grid"],["Vehicles","car-front"],["Rentals","clipboard-list"],["SQLite Lab","database"]].forEach(([s,i],j)=>{const a=frame(nav,s,10,92+j*61,rail-20,50,j===active?(dark?"#24372B":"#30493B"):null,null,8);icon(a,i,mini?23:12,mini?7:15,j===active?c.navActive:c.nav);const t=tx(a,"Label",s,mini?0:42,mini?30:15,mini?9:13,j===active?c.navActive:c.nav,4);if(mini)t.x=(a.width-t.width)/2;});const ss=tx(nav,"Fictional session",mini?"DEMO":"Fictional session",0,H-100,10,c.nav,4);ss.x=(rail-ss.width)/2;const bar=frame(f,"Workspace toolbar",rail,32,W-rail,56,c.bg);tx(bar,"Breadcrumb","WORKSPACE  /  "+["OVERVIEW","VEHICLES","RENTALS","SQLITE LAB"][active],26,22,11,c.muted,4);action(bar,"New rental",active===3?"Main rental ↗":"+ New rental",W-rail-172,7,148,c.accent,c.on)}
const footer=frame(f,"Status strip",rail,H-28,W-rail,28,c.surface,c.line);tx(footer,"Session disclaimer","FICTIONAL DEMO  /  Static concept  /  No transactions",20,7,10,c.muted,3);tx(footer,"Direction",name.toUpperCase()+"  /  D1 v0.2",W-rail-160,7,10,c.muted,4)}

function panel(p,name,x,y,w,h,c){return frame(p,name,x,y,w,h,c.surface,c.line,12)}
function row(p,name,value,x,y,w,c){tx(p,name,name,x,y,12,c.muted,3);const t=tx(p,name+" value",value,0,y,13,c.ink,4);t.x=x+w-t.width;}
function rule(p,y,w,c){rect(p,"Divider",20,y,w-40,1,c.line)}
function disabled(p,name,label,x,y,w,c){return action(p,name,label,x,y,w,c.soft,c.muted)}
function field(p,label,val,x,y,w,c){tx(p,label,label,x,y,11,c.muted,4);const a=frame(p,label+" field",x,y+19,w,42,c.bg,c.line,7);tx(a,"Value",val,12,11,14,c.ink,3)}

function label(p,n,s,x,y,c){return tx(p,n,s,x,y,11,c.muted,4)}

function build(name,mode,W,H,i){
 const c=palettes[name],light=name==="Precision",dark=name==="Obsidian",compact=W<1400,rail=light?0:dark||compact?88:218,X=rail+24,C=W-X-24,top=light?110:99;
 const key=name.toLowerCase()+"-"+mode+"-"+W;
 const f=frame(p,"D1 v0.2 | "+name+" | "+mode+" | "+W+"×"+H,startX+(i%3)*1600,baseY+Math.floor(i/3)*1000,W,H,c.bg);roots.push({name,mode,W,H,id:f.id,key});
 shell(f,name,W,H,c,rail,compact,mode==="fleet-min"?1:mode==="lab-lifecycle"?3:2);
 const isFleet=mode==="fleet-min";
 label(f,"Section",mode==="lab-lifecycle"?"SQLITE LAB / ISOLATED TEST DATA":mode==="feedback-states"?"STATE AND ACCESSIBILITY STUDIES":"MINIMUM WINDOW / 1024 × 660",X,top,c);
 tx(f,"Heading",isFleet?"Fleet register":mode==="rental-min"?"Rental register":mode==="lab-lifecycle"?"Lab lifecycle":"Feedback & focus states",X,top+16,29,c.ink,0);
 tx(f,"Subtitle",isFleet?"131 vehicles • 130 available • 1 rented":mode==="rental-min"?"2 fictional contracts • 1 overdue":mode==="lab-lifecycle"?"Alternative controller states. No main fleet data or customer information.":"Static alternatives. No transaction executed.",X,top+55,12,c.muted);
 const y=top+82,end=H-44,B=end-y;
 if(mode==="fleet-min"||mode==="rental-min"){
 const bar=panel(f,"Query toolbar",X,y,C,52,c);
 const search=frame(bar,"Keyboard focus example",8,5,Math.min(235,C-470),42,c.bg,c.accent,7);search.strokeWeight=2;
 tx(search,"Search placeholder",isFleet?"Search ID, make or model":"Search rental / vehicle ID",10,12,12,c.ink,3);
 const sx=search.width+15;outline(bar,"Status","All statuses ▾",sx,5,114,c);outline(bar,"Sort","ID ↑",sx+122,5,66,c);
 if(isFleet){outline(bar,"Gallery","Gallery",C-150,5,64,c);outline(bar,"Table","Table",C-78,5,70,c,true)}
 else {const t=tx(bar,"Matches","2 matches",0,18,11,c.muted);t.x=C-18-t.width}
 const yy=y+64,h=end-yy,side=292,m=C-side-12;
 const list=panel(f,"Register",X,yy,m,h,c),ins=panel(f,"Inspector",X+m+12,yy,side,h,c);
 tx(list,"Title",isFleet?"Vehicles":"Contracts",14,12,18,c.ink,1);
 const cols=isFleet?[14,Math.round(m*.16),Math.round(m*.55),Math.round(m*.78)]:[14,Math.round(m*.15),Math.round(m*.55),Math.round(m*.78)];
 const hd=frame(list,"Table header",8,43,m-16,30,c.soft,null,5);
 (isFleet?["ID","Model","Daily rate","Status"]:["ID","Vehicle","Booked","Status"]).forEach((s,j)=>tx(hd,"Column",s,cols[j]-8,8,10,c.muted,4));
 const rs=isFleet?records.map(v=>[v[0],v[1],"R"+v[2],v[3]]):[["R001","Ford Ranger","R1,400.00","Overdue"],["R002","Toyota Corolla","R900.00","Returned"]];
 rs.forEach((v,j)=>{const a=frame(list,"Row "+v[0],8,79+j*38,m-16,35,j===0?c.soft:null,j===0?c.accent:null,5);v.forEach((s,z)=>tx(a,"Value",s,cols[z]-8,9,11,z===3&&s!=="Available"&&s!=="Returned"?c.warning:c.ink,z===0||z===3?4:2))});
 tx(list,"List note",isFleet?"First 6 of 131 • scroll for more":"Expected return shown in inspector.",14,h-19,10,c.muted);
 label(ins,"Context",isFleet?"SELECTED VEHICLE  /  C001":"SELECTED CONTRACT  /  R001",16,13,c);
 if(isFleet){
 tx(ins,"Vehicle","Toyota Corolla",16,37,25,c.ink,0);tx(ins,"Status","Available • Car / 4 doors",16,73,12,c.accent,4);
 tx(ins,"Rate","R450.00 / day",16,111,24,c.ink,5);tx(ins,"History guard","Rental history R002 retained.",16,154,12,c.muted);
 tx(ins,"Photo note","Reference photo not imported.",16,177,11,c.muted);
 action(ins,"Rental","Start rental",16,h-104,side-32,c.accent,c.on);outline(ins,"Photo options","Photo options",16,h-54,(side-38)/2,c);disabled(ins,"Removal lock","Remove • locked",22+(side-38)/2,h-54,(side-38)/2,c);
 }else{
 tx(ins,"Overdue","14 days overdue",16,36,24,c.warning,0);tx(ins,"Vehicle","Ford Ranger · C002",16,71,16,c.ink,4);tx(ins,"Customer","Demo Customer A",16,94,12,c.muted);
 [["Started","28 Oct 2026"],["Expected","30 Oct 2026"],["Booked","R1,400.00"],["Actual return","Not returned"]].forEach(([a,b],j)=>row(ins,a,b,16,124+j*25,side-32,c));
 action(ins,"Review return","Review return",16,h-104,side-32,c.accent,c.on);disabled(ins,"Archive locked","Archive • locked",16,h-54,(side-38)/2,c);disabled(ins,"Delete locked","Delete • locked",22+(side-38)/2,h-54,(side-38)/2,c);
 }
 }else if(mode==="lab-lifecycle"){
 const g=14,w=(C-2*g)/3,h=(B-g)/2;
 const states=[
 ["01 / READY","Preview 3 days","1 available • 0 active • 0 history","No issued rental","R0.00 active booked","Preview quote"],
 ["02 / QUOTED","Review quote","1 available • 0 active • 0 history","R1,350.00 quote • not payment","No issued rental","Confirm booking"],
 ["03 / ACTIVE","R001 active","0 available • 1 active • 0 history","R1,350.00 active booked","C001 unavailable","Return rental"],
 ["04 / RETURNED","R001 returned","1 available • 0 active • 1 history","R0.00 active booked","Original booked amount retained","Archive rental"],
 ["05 / ARCHIVED","History preserved","1 available • 0 active • 1 history","R001 archived","R0.00 active booked","Retire vehicle"],
 ["06 / RETIRED","Workflow complete","0 available • 0 active • 1 history","C001 retired; R001 retained","Resets when app closes","No further action"]];
 states.forEach((s,j)=>{const a=panel(f,s[0],X+j%3*(w+g),y+Math.floor(j/3)*(h+g),w,h,c);label(a,"Stage",s[0],18,15,c);tx(a,"Title",s[1],18,38,23,c.ink,0);s.slice(2,5).forEach((v,k)=>tx(a,"Verified fact",v,18,80+k*24,12,c.muted));if(j<5)action(a,"Eligible action",s[5],18,h-57,w-36,c.accent,c.on);else disabled(a,"No action",s[5],18,h-57,w-36,c)});
 }else{
 const gap=14,w=(C-gap*2)/3,h=(B-gap)/2;
 const states=[
 ["01 / FOCUS","Search contracts","Visible 2px focus outline.","Tab continues to status filter.","Search R001","focus"],
 ["02 / NO RESULTS","No matching contracts","No stale selection or details.","Clear the filter to recover.","Clear filters","action"],
 ["03 / UNAVAILABLE READ","Fleet snapshot unavailable","Counts and details hidden.","Retry the affected Lab read.","Retry Fleet read","action"],
 ["04 / FAILED RETURN","Return not saved","R001 remains active.","No availability change or receipt.","Review return again","action"],
 ["05 / DESTRUCTIVE REVIEW","Delete archived R002?","Hypothetical archived state only.","Permanent deletion needs consent.","Cancel","action"],
 ["06 / INVALID DURATION","Check rental duration","Enter a whole number from 1–365.","Confirm remains unavailable.","Confirm • locked","disabled"]];
 states.forEach((s,j)=>{const a=panel(f,s[0],X+j%3*(w+gap),y+Math.floor(j/3)*(h+gap),w,h,c);label(a,"State",s[0],18,15,c);tx(a,"Title",s[1],18,40,21,c.ink,0);tx(a,"Description",s[2],18,82,12,c.muted);tx(a,"Recovery",s[3],18,107,12,c.muted);if(s[5]==="focus"){const a2=frame(a,"Focused search",18,h-57,w-36,42,c.bg,c.accent,7);a2.strokeWeight=2;tx(a2,"Value",s[4],12,12,12,c.ink)}else if(s[5]==="disabled")disabled(a,"Disabled confirmation",s[4],18,h-57,w-36,c);else action(a,"Recovery action",s[4],18,h-57,w-36,c.accent,c.on)});
 }
}
for(const [j,[mode,W,H]] of [["fleet-min",1024,660],["rental-min",1024,660],["lab-lifecycle",1500,860],["feedback-states",1500,860]].entries())for(const [i,name] of Object.keys(palettes).entries())build(name,mode,W,H,j*3+i);
return {roots,createdNodeIds:ids,nodeCount:ids.length};
