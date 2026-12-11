/* Full catalogue and original-only demonstration. */
illustration=illustrationOnly;
let cataloguePage=0;
const pageSize=12;
const oldFleet=fleet,oldInspector=paintInspector,oldRender=render,oldDrawClosure=drawClosure;
const refAvailable=v=>!!v&&!!originals[v.asset]&&!illustrationOnly;
const genericCar=closureImage;
closureImage=function(v,useIllustration=illustration){
 if(!useIllustration&&refAvailable(v))return '<div class="photo-stage"><img src="'+photos[v.asset]+'" alt="'+safe(v.name)+' model reference"></div><span class="disclosure">MODEL REFERENCE / NOT A UNIT PHOTO</span>';
 if(v.kind!=='Motorcycle')return genericCar(v,true);
 const svg='<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 640 300"><rect width="640" height="300" fill="#202938"/><g fill="#101114" stroke="#9AA9BD" stroke-width="8"><circle cx="186" cy="205" r="44"/><circle cx="443" cy="205" r="44"/></g><path d="M186 205l90-94 55 94h-145l58-66h109l90 66-58-110h-43m-93 16h65m-28 0 14-30h45" fill="none" stroke="#E6EDF7" stroke-width="9" stroke-linejoin="round"/><path d="M266 128h90l-40 45h-72z" fill="#A9BCD2"/><path d="M79 256H561" stroke="#659AFF" stroke-width="2"/></svg>';
 return '<div class="photo-stage"><img src="data:image/svg+xml,'+encodeURIComponent(svg)+'" alt="Original generic motorcycle category illustration"></div><span class="disclosure">CATEGORY ILLUSTRATION / NOT A MODEL OR UNIT PHOTO</span>';
};
openReference=function(id,trigger){const v=get(id);if(!refAvailable(v))return;referenceOrigin=trigger;document.getElementById('reference-title').textContent=v.name;const im=document.getElementById('reference-image');im.src=originals[v.asset];im.alt=v.name+' original model reference';referenceDialog.showModal()};
function gateRefs(){for(const b of view.querySelectorAll('[data-reference]'))if(!refAvailable(get(b.dataset.reference))){b.disabled=true;b.textContent='No model reference in this variant'}const t=view.querySelector('[data-closure=illustration]');if(t&&illustrationOnly){t.disabled=true;t.textContent='Original artwork only'}}
fleet=function(){return oldFleet().replace('131 fleet records · Six mapped model references in this prototype','131 pinned fleet records · 60 mapped references / 71 fallback records').replace('<div class="closure-toolbar">','<div class="closure-toolbar"><button class="secondary" data-catalogue="clear">Clear selection</button>').replace('<option value="rate">Rate ↑</option>','<option value="rate">Rate ↑</option><option value="name">Name ↑</option>')};
matches=function(){let list=vehicles.filter(v=>(v.id+' '+v.name).toLowerCase().includes(query.toLowerCase())&&(filter==='all'||(filter==='available'&&!v.rented)||(filter==='rented'&&v.rented)));if(sort==='rate')list.sort((a,b)=>a.rate-b.rate||a.id.localeCompare(b.id));else if(sort==='name')list.sort((a,b)=>a.name.localeCompare(b.name)||a.id.localeCompare(b.id));return list};
paintInspector=function(){oldInspector();const v=get(selected),el=view.querySelector('#inspector .inspector-copy');if(v&&el)el.insertAdjacentHTML('afterbegin','<p class="sub">'+safe(v.kind)+' · '+v.extra+(v.kind==='Car'?' doors':' cc')+'</p>');gateRefs()};
paintFleet=function(){
 const list=matches();if(selected&&!list.some(v=>v.id===selected))selected=null;
 cataloguePage=Math.max(0,Math.min(cataloguePage,Math.max(0,Math.ceil(list.length/pageSize)-1)));
 const shown=list.slice(cataloguePage*pageSize,(cataloguePage+1)*pageSize),r=document.getElementById('results');
 const controls='<div class="catalogue-pagination"><span role="status">'+list.length+' of 131 records · '+(shown.length?cataloguePage*pageSize+1:0)+'–'+(cataloguePage*pageSize+shown.length)+'</span><button class="secondary" data-catalogue="previous" '+(cataloguePage===0?'disabled':'')+'>Previous</button><button class="secondary" data-catalogue="next" '+((cataloguePage+1)*pageSize>=list.length?'disabled':'')+'>Next</button></div>';
 const content=mode==='gallery'?'<div class="gallery">'+shown.map(v=>'<button class="car" data-car="'+v.id+'" aria-pressed="'+(v.id===selected)+'">'+img(v)+'<div class="car-body"><small class="sub">'+v.id+' · '+v.kind+'</small><h3>'+safe(v.name)+'</h3><div class="row"><strong>'+fmt(v.rate)+'/day</strong><small class="'+(v.rented?'overdue':'available')+'">'+(v.rented?'Rented':'Available')+'</small></div></div></button>').join('')+'</div>':'<div class="block"><table class="table"><thead><tr><th>ID / Model</th><th>Rate/day</th><th>Status</th></tr></thead><tbody>'+shown.map(v=>'<tr><td><button class="link" data-car="'+v.id+'" aria-pressed="'+(v.id===selected)+'">'+v.id+' · '+safe(v.name)+'</button></td><td>'+fmt(v.rate)+'</td><td>'+(v.rented?'Rented':'Available')+'</td></tr>').join('')+'</tbody></table></div>';
 r.innerHTML=controls+(list.length?content:'<div class="empty">No matching vehicles. Change the search or filter.</div>');paintInspector()
};
render=function(){oldRender();gateRefs()};
view.addEventListener('input',e=>{if(e.target.id==='query')cataloguePage=0},true);
view.addEventListener('change',e=>{if(['filter','sort'].includes(e.target.id))cataloguePage=0},true);
view.addEventListener('click',e=>{const b=e.target.closest('[data-catalogue]');if(!b||b.disabled)return;e.stopImmediatePropagation();const a=b.dataset.catalogue;if(a==='clear')selected=null;else cataloguePage+=a==='next'?1:-1;paintFleet();const next=view.querySelector('[data-catalogue='+a+']');if(next&&!next.disabled)next.focus();else view.querySelector('[data-car]')?.focus()},true);
drawClosure=function(){oldDrawClosure();if(illustrationOnly){const t=closureDialog.querySelector('[data-closure-dialog=art]');if(t){t.disabled=true;t.textContent='Original artwork only'}}};
document.addEventListener('keydown',e=>{const d=closureDialog.open?closureDialog:referenceDialog.open?referenceDialog:null;if(!d||e.key!=='Tab')return;const items=[...d.querySelectorAll('button:not(:disabled),input:not(:disabled),select:not(:disabled),a[href]')].filter(x=>x.getClientRects().length);if(!items.length)return;if(e.shiftKey&&document.activeElement===items[0]){e.preventDefault();items.at(-1).focus()}else if(!e.shiftKey&&document.activeElement===items.at(-1)){e.preventDefault();items[0].focus()}},true);
