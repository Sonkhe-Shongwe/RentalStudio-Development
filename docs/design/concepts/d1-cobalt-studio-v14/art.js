/* Authored generic body-style illustrations; not model, trim or unit representations. */
const artGroups={
 sedan:['Toyota Corolla','Honda Civic','BMW 320i','Nissan Almera','Mercedes-Benz C-Class','BMW M3','Tesla Model 3'],
 hatch:['Hyundai i20','Suzuki Swift','Kia Picanto','Volkswagen Polo','Toyota Starlet','Mazda Mazda3','Hyundai Grand i10','Volkswagen Golf GTI','Mercedes-AMG A 45','Toyota GR Yaris','Volkswagen Golf R','Honda Civic Type R','MINI Cooper','Renault Kwid','Opel Corsa'],
 suv:['Toyota Fortuner','Toyota Corolla Cross','Mazda CX-5','Renault Kiger','Haval Jolion','Chery Tiggo 4','Jeep Wrangler','Suzuki Jimny','Hyundai Creta','Nissan Magnite','Toyota Urban Cruiser','Ford EcoSport','Volkswagen T-Cross','Mercedes-Benz G-Class','Land Rover Range Rover Sport','Land Rover Defender','Toyota Land Cruiser Prado','Lexus RX','BMW X5','Mercedes-Benz GLC','Audi Q5','Volvo XC60','BYD Atto 3','Nissan Qashqai','Hyundai Tucson'],
 pickup:['Ford Ranger','Toyota Hilux','Nissan Navara','Isuzu D-Max','Mitsubishi Triton'],
 van:['Hyundai Staria','Volkswagen Caddy','Toyota Quantum'],
 coupe:['BMW M4','Porsche 911','Ford Mustang GT','Toyota GR Supra','Nissan GT-R','Audi R8'],
 wagon:['Audi RS6 Avant'],
 street:['Honda CB500F','Yamaha MT-07','KTM Duke 390','BMW G 310 R'],
 sport:['Kawasaki Ninja 400','Honda CBR500R'],
 adventure:['Suzuki V-Strom 650','Yamaha Tenere 700']
};
const artMap=new Map(Object.entries(artGroups).flatMap(([k,names])=>names.map(n=>[n,k])));
const artClass=v=>artMap.get(v.name)||(v.kind==='Motorcycle'?'street':'sedan');
const artLabels={sedan:'Sedan',hatch:'Hatchback',suv:'SUV',pickup:'Pickup',van:'Van',coupe:'Coupe',wagon:'Wagon',street:'Street motorcycle',sport:'Sport motorcycle',adventure:'Adventure motorcycle'};
const artProfiles={
 sedan:['M89 183Q91 165 115 155L185 144 244 101Q267 87 330 91L374 99 436 139 508 151Q550 161 552 190L541 214H91Z','M195 143L253 105Q280 97 324 101L369 108 421 142Z'],
 hatch:['M89 183Q93 156 125 150L182 139 239 94Q268 86 354 92L423 105 463 147 518 158Q545 169 547 195L537 214H94Z','M195 139L246 102Q276 94 351 101L416 113 443 142Z'],
 suv:['M86 184L99 143 168 133 210 83Q228 74 356 79L443 91 489 140 529 149 552 182 548 214H84Z','M181 132L217 91 353 88 435 101 463 133Z'],
 pickup:['M84 181L94 146 172 133 219 85 330 85 376 133 386 146H532L553 163V210H84Z','M184 132L225 94H325L361 132Z'],
 van:['M84 180L106 123 155 75Q178 66 407 71L506 88 540 138 555 181 549 214H85Z','M115 132L163 84 402 80 493 97 515 132Z'],
 coupe:['M87 183Q90 164 126 155L198 140 253 108Q294 87 340 103L405 139 506 152Q542 160 553 190L539 214H93Z','M210 140L261 115Q299 99 335 111L390 140Z'],
 wagon:['M86 181L99 150 177 137 238 96Q267 87 406 96L470 112 495 147 535 159 549 185 542 214H87Z','M190 137L245 104Q273 95 399 104L459 119 477 140Z']
};
function studioArt(v){
 const k=artClass(v),motor=['street','sport','adventure'].includes(k),label=artLabels[k];
 const wheel=(x,y,r)=>'<g><circle cx="'+x+'" cy="'+y+'" r="'+r+'" fill="#0d1118" stroke="#66778b" stroke-width="2"/><circle cx="'+x+'" cy="'+y+'" r="'+(r*.62)+'" fill="#344354" stroke="#b9c8d9" stroke-width="2"/><path d="M'+(x-r*.45)+' '+y+'h'+(r*.9)+'M'+x+' '+(y-r*.45)+'v'+(r*.9)+'" stroke="#aebdce" stroke-width="2"/><circle cx="'+x+'" cy="'+y+'" r="5" fill="#dce6f0"/></g>';
 const body=motor?'<path d="M180 210L266 118 324 202 180 210 250 155 375 152 457 210 406 '+(k==='adventure'?84:108)+' 367 106" stroke="#a9bdd3" stroke-width="10" fill="none" stroke-linejoin="round"/><path d="M245 126Q276 105 335 119L374 147 326 179 265 169Z" fill="url(#metal)" stroke="#d1dce8" stroke-width="2"/><path d="M212 123H270L286 138H218Z" fill="#556579"/>'+(k==='sport'?'<path d="M335 115L396 120 425 159 360 174 326 160Z" fill="url(#metal)" stroke="#acbbcc"/>':k==='adventure'?'<path d="M381 108L373 70 397 81 410 112Z" fill="#586e85" stroke="#b2c6dd"/>':'')+wheel(180,210,42)+wheel(457,210,42):'<path d="'+artProfiles[k][0]+'" fill="url(#metal)" stroke="#e3ebf4" stroke-width="2"/><path d="'+artProfiles[k][1]+'" fill="#344b62" stroke="#b5c5d6" stroke-width="1.5"/><path d="M323 99L329 141M110 175Q310 148 526 175M106 204H534" fill="none" stroke="#6b8096" stroke-width="2"/><path d="M101 173L125 170M522 171L545 176" stroke="#f1f5fa" stroke-width="5" stroke-linecap="round"/>'+wheel(179,210,36)+wheel(459,210,36);
 const svg='<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 640 300"><defs><linearGradient id="bg" x2="0" y2="1"><stop stop-color="#263344"/><stop offset="1" stop-color="#101722"/></linearGradient><linearGradient id="metal" x2="0" y2="1"><stop stop-color="#eef3f9"/><stop offset=".46" stop-color="#a6b7ca"/><stop offset="1" stop-color="#62768c"/></linearGradient><radialGradient id="halo"><stop stop-color="#647d9b" stop-opacity=".36"/><stop offset="1" stop-color="#263344" stop-opacity="0"/></radialGradient></defs><rect width="640" height="300" fill="url(#bg)"/><ellipse cx="320" cy="132" rx="300" ry="132" fill="url(#halo)"/><path d="M0 250H640M70 270H570" stroke="#60748d" stroke-opacity=".35"/><ellipse cx="320" cy="248" rx="251" ry="16" fill="#070c13" opacity=".72"/>'+body+'<path d="M40 39h28m-28 0v20m560-20h-28m28 0v20" stroke="#90b9ff" stroke-width="1.5" fill="none"/></svg>';
 return '<div class="photo-stage studio-art" data-art-class="'+k+'"><img src="data:image/svg+xml,'+encodeURIComponent(svg)+'" alt="Original generic '+label.toLowerCase()+' body-style illustration"></div><span class="disclosure">'+label.toUpperCase()+' STUDY / NOT A MODEL OR UNIT PHOTO</span>';
}
closureImage=function(v,useIllustration=illustration){
 if(!useIllustration&&refAvailable(v))return '<div class="photo-stage studio-reference"><img src="'+photos[v.asset]+'" alt="'+safe(v.name)+' model reference"></div><span class="disclosure">MODEL REFERENCE / NOT A UNIT PHOTO</span>';
 return studioArt(v);
};
