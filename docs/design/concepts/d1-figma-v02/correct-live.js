const ids=[];
const nodes={};for(const id of ["6:39","6:40","6:50","6:52","6:54","6:243","6:245","6:246","6:247","6:248","6:249","6:250","6:305","6:307"]){const n=await figma.getNodeByIdAsync(id);if(!n)throw Error("Missing "+id);nodes[id]=n;}
for(const id of ["6:40","6:52","6:54","6:245","6:246","6:247","6:250","6:305","6:307"]){const n=nodes[id];if(n.type!=="TEXT")throw Error("Not text "+id);await figma.loadFontAsync(n.fontName);}
const set=(id,props)=>{const n=nodes[id];for(const [k,v] of Object.entries(props))n[k]=v;ids.push(id)};
set("6:39",{x:44,y:738});set("6:40",{x:32,y:752});set("6:54",{y:147});set("6:307",{y:150});
const a=nodes["6:243"];if(a.type!=="FRAME")throw Error("Wrong target");a.resize(348,140);ids.push(a.id);
set("6:245",{fontSize:42,y:38});set("6:246",{x:110,y:55,fontSize:20});set("6:247",{characters:"Available",x:211,y:58,fontSize:12});set("6:248",{y:96});set("6:249",{y:96});set("6:250",{y:112});
const parent=nodes["6:50"];if(parent.type!=="FRAME")throw Error("Wrong parent");
const fonts=[{family:"Space Grotesk",style:"Medium"},{family:"Inter",style:"Medium"}];await Promise.all(fonts.map(f=>figma.loadFontAsync(f)));
function add(name,value,x,y,size,font,color){const n=figma.createText();n.fontName=fonts[font];n.name=name;n.fontSize=size;n.characters=value;n.fills=[{type:"SOLID",color}];parent.appendChild(n);n.x=x;n.y=y;return n.id}
const created=[add("Availability percentage","99.2%",715,48,48,0,{r:0.72,g:0.97,b:0.55}),add("Availability context","SHARE OF FLEET AVAILABLE",715,113,11,1,{r:0.74,g:0.82,b:0.74})];
return {mutatedNodeIds:ids,createdNodeIds:created,readinessHeight:a.height};