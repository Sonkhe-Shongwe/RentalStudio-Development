
/* Provisional D1 extension. No native or persistence calls. */
let illustration=false, rentalFilter='all', rentalQuery='', rentalSelected='R001', labStep=0;
const baseFleet=fleet, baseInspector=paintInspector, baseBook=book, baseNav=drawNav, baseRender=render;
const sampleContracts=Object.freeze([
 Object.freeze({id:'R001',vehicle:'C002',model:'Ford Ranger',value:'R1,400.00',state:'Overdue',date:'30 Oct 2026'}),
 Object.freeze({id:'R002',vehicle:'C001',model:'Toyota Corolla',value:'R900.00',state:'Returned',date:'Returned'})
]);
function closureImage(v,useIllustration=illustration){
 if(!useIllustration)return '<div class="photo-stage" style="--image:url('+photo(v)+')"><img src="'+photo(v)+'" alt="'+safe(v.name)+' model reference"></div><span class="disclosure">FRAMED MODEL REFERENCE / NOT A UNIT PHOTO</span>';
 // Original generic silhouette, not a reproduction of a specific vehicle/model.
 const svg='<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 640 300"><defs><linearGradient id="g" x2="1" y2="1"><stop stop-color="#1C2430"/><stop offset="1" stop-color="#101114"/></linearGradient></defs><rect width="640" height="300" fill="url(#g)"/><path d="M64 213H576M116 171l35-57 85-16 122 4 72 56 67 14 16 30H104z" fill="#B8C6D8" stroke="#E6EDF7" stroke-width="3"/><path d="M163 119l75-12 112 4 58 47H137z" fill="#344961"/><circle cx="185" cy="201" r="31" fill="#101114" stroke="#9AA9BD" stroke-width="6"/><circle cx="442" cy="201" r="31" fill="#101114" stroke="#9AA9BD" stroke-width="6"/><path d="M79 234H561" stroke="#659AFF" stroke-width="2"/></svg>';
 return '<div class="photo-stage"><img src="data:image/svg+xml,'+encodeURIComponent(svg)+'" alt="Original generic car category illustration"></div><span class="disclosure">ORIGINAL CATEGORY ILLUSTRATION / NOT A MODEL OR UNIT PHOTO</span>';
}
function eligibility(action,id,restricted,archived=false){
 if(restricted&&['add','remove','photo','delete'].includes(action))return 'Unavailable in the fixed fictional session.';
 if(action==='remove'&&['C001','C002'].includes(id))return 'Vehicle has rental history or an active rental.';
 if(action==='return'&&id!=='R001')return 'Only an active rental can be returned.';
 if(action==='archive'&&id!=='R002')return 'Only a returned rental can be archived.';
 if(action==='delete'&&!(id==='R002'&&archived))return 'Neither pinned contract is archived. Permanent deletion is unavailable.';
 return '';
}
const closureDialog=document.createElement('dialog');
closureDialog.id='closure-dialog';closureDialog.setAttribute('aria-labelledby','closure-title');
document.body.append(closureDialog);
let closureOrigin=null, closureAction='', closureId='', closureRestricted=false, closureArchived=false, closurePreviewIllustration=false;
const actionTitle={add:'Add vehicle',remove:'Remove vehicle',photo:'Photo treatment',return:'Review return',archive:'Review archive',delete:'Permanent deletion',stale:'Stale quote',failure:'Write failure',receipt:'Receipt design'};
function showClosure(action,id,trigger){
 closureOrigin=trigger;closureAction=action;closureId=id;closureRestricted=false;closureArchived=false;closurePreviewIllustration=illustration;
 drawClosure();closureDialog.showModal();
}
function drawClosure(){
 const a=closureAction,id=closureId,reason=eligibility(a,id,closureRestricted,closureArchived),phrase=a==='remove'?'REMOVE '+id:a==='delete'?'DELETE '+id:'';
 let body='';
 if(a==='add')body='<div class="fields"><div class="field"><label for="demo-type">Vehicle category</label><select id="demo-type"><option>Car</option><option>Motorcycle</option></select></div><div class="field"><label>Illustrative model</label><output>Fictional sample model</output></div><div class="field"><label for="demo-rate">Daily rate (R)</label><input id="demo-rate" type="number" min="0.01" max="1000000" step="0.01" value="450" required></div><div class="field"><label for="demo-spec" id="demo-spec-label">Doors (2–8)</label><input id="demo-spec" type="number" min="2" max="8" step="1" value="4" required></div></div><p class="sub">Native controller generates the ID and validates the category-specific specification. No ID is generated here.</p>';
 if(a==='remove')body='<p>Selected vehicle: <strong>'+safe(id)+'</strong>. Native removal requires no active or historical rental reference.</p><div class="field"><label for="closure-phrase">Type '+safe(phrase)+' to rehearse confirmation</label><input id="closure-phrase" autocomplete="off" placeholder="'+safe(phrase)+'" '+(reason?'disabled':'')+'></div>';
 if(a==='photo')body='<p>Original photo remains unchanged. Review a generic category illustration rather than importing a third-party asset.</p><div class="closure-art">'+closureImage(get(id)||vehicles[0],closurePreviewIllustration)+'</div><button class="secondary" data-closure-dialog="art">Toggle reference / illustration</button><p class="sub">Native replace/restore remains subject to catalogue mode and verified local asset rules.</p>';
 if(a==='return')body='<div class="fields"><div class="field"><label>Contract</label><output>'+safe(id)+'</output></div><div class="field"><label>Actual return date (fixed sample)</label><output>13 Nov 2026</output></div></div><p>Review the actual return date; save must succeed before fleet availability changes.</p>';
 if(a==='archive')body='<p>Archive '+safe(id)+' only after return. History and vehicle references are retained.</p>';
 if(a==='delete')body='<p>Only an archived rental may be permanently deleted in catalogue mode. Exact DELETE ID confirmation is required in native workflow.</p>'+(id==='R002'?'<label><input type="checkbox" id="closure-archived" '+(closureArchived?'checked':'')+'> Rehearse hypothetical archived R002</label><p class="sub">Hypothetical state only; the pinned R002 remains returned, not archived.</p>':'')+'<div class="field"><label for="closure-phrase">Type '+safe(phrase)+' to rehearse confirmation</label><input id="closure-phrase" autocomplete="off" placeholder="'+safe(phrase)+'" '+(reason?'disabled':'')+'></div>';
 if(a==='stale')body='<p class="overdue">Quote is no longer current. Recheck availability, daily rate and dates before submitting again.</p>';
 if(a==='failure')body='<p class="overdue">Simulated write rejected. No rental ID, receipt or availability change. Preserve the draft and retry after resolving the cause.</p>';
 if(a==='receipt')body='<div class="notice"><strong>Illustrative receipt layout only</strong><p>No rental was created. A native receipt is shown only after confirmed durable save.</p></div><div class="fields"><div class="field"><label>Rental identifier</label><output>Not issued</output></div><div class="field"><label>Booked value</label><output>'+fmt(get(selected).rate*duration)+'</output></div></div>';
 const administrative=['add','remove','photo','return','archive','delete'].includes(a);
 closureDialog.innerHTML='<div class="closure-head"><div><p class="eyebrow">D1 / Fictional state rehearsal</p><h2 id="closure-title">'+actionTitle[a]+'</h2></div><button class="secondary" data-closure-dialog="close" autofocus>Close</button></div><div class="closure-body">'+(administrative?'<label for="closure-mode">Rehearsal mode</label><select id="closure-mode"><option value="catalogue">Catalogue</option><option value="fixed" '+(closureRestricted?'selected':'')+'>Fixed fictional session</option></select>':'')+body+(reason?'<p class="closure-error" role="status">'+safe(reason)+'</p>':'')+'<div class="notice">Prototype only. No application, file, rental or database changes.</div><div class="closure-actions"><button class="secondary" data-closure-dialog="close">Cancel</button>'+(administrative?'<button id="closure-confirm" class="primary" data-closure-dialog="confirm" '+(reason||phrase?'disabled':'')+'>Rehearse action</button>':a==='stale'?'<button class="primary" data-closure-dialog="refresh">Re-review details</button>':'')+'</div><p id="closure-result" role="status"></p></div>';
}
closureDialog.addEventListener('change',e=>{if(e.target.id==='closure-mode'){closureRestricted=e.target.value==='fixed';drawClosure();document.getElementById('closure-mode').focus()}else if(e.target.id==='closure-archived'){closureArchived=e.target.checked;drawClosure();document.getElementById('closure-archived').focus()}else if(e.target.id==='demo-type'){const car=e.target.value==='Car',spec=document.getElementById('demo-spec');spec.min=car?2:50;spec.max=car?8:3000;spec.value=car?4:250;document.getElementById('demo-spec-label').textContent=car?'Doors (2–8)':'Engine capacity cc (50–3000)'}});
closureDialog.addEventListener('input',e=>{if(e.target.id==='closure-phrase')document.getElementById('closure-confirm').disabled=!!eligibility(closureAction,closureId,closureRestricted,closureArchived)||e.target.value!==(closureAction==='delete'?'DELETE ':'REMOVE ')+closureId;});
closureDialog.addEventListener('click',e=>{
 const b=e.target.closest('[data-closure-dialog]');if(!b||b.disabled)return;
 const a=b.dataset.closureDialog;
 if(a==='close')closureDialog.close();
 if(a==='art'){closurePreviewIllustration=!closurePreviewIllustration;drawClosure();closureDialog.querySelector('[data-closure-dialog=art]').focus();}
 if(a==='refresh'){closureDialog.close();step=1;openPage('booking');}
 if(a==='confirm'){
  if(eligibility(closureAction,closureId,closureRestricted,closureArchived))return;
  if(['remove','delete'].includes(closureAction)&&document.getElementById('closure-phrase').value!==(closureAction==='delete'?'DELETE ':'REMOVE ')+closureId)return;
  if(closureAction==='add'&&(!document.getElementById('demo-rate').reportValidity()||!document.getElementById('demo-spec').reportValidity()))return;
  document.getElementById('closure-result').textContent='Rehearsal complete. No record changed.';b.disabled=true;
 }
});
closureDialog.addEventListener('close',()=>{if(closureOrigin?.isConnected)closureOrigin.focus();closureOrigin=null;});
fleet=function(){return baseFleet().replace('<div class="fleet-layout">','<div class="closure-toolbar"><button class="secondary" data-closure="add">Add vehicle</button><button class="secondary" data-closure="illustration">'+(illustration?'Use model references':'Use original illustrations')+'</button></div><div class="fleet-layout">')};
paintInspector=function(){baseInspector();const el=document.querySelector('#inspector .inspector-copy');if(el){el.insertAdjacentHTML('beforeend','<button class="secondary" data-closure="photo">Photo treatment</button><button class="secondary" data-closure="remove">Removal eligibility</button>')}};
function contractMatches(r){
 const q=rentalQuery.trim().toLowerCase();
 const search=r.id.toLowerCase().includes(q)||r.vehicle.toLowerCase().includes(q);
 return search&&(rentalFilter==='all'||(rentalFilter==='history'&&r.state!=='Overdue')||(rentalFilter==='active'&&r.state==='Overdue')||r.state.toLowerCase()===rentalFilter);
}
function paintContracts(){
 const list=sampleContracts.filter(contractMatches);
 if(!list.some(r=>r.id===rentalSelected))rentalSelected=list[0]?.id||null;
 const r=list.find(x=>x.id===rentalSelected);
 document.getElementById('contract-rows').innerHTML=list.length?'<table class="table"><thead><tr><th>Contract / vehicle</th><th>Booked value</th><th>Status</th></tr></thead><tbody>'+list.map(x=>'<tr><td><button class="link" data-contract="'+x.id+'" aria-pressed="'+(x.id===rentalSelected)+'">'+x.id+' · '+x.vehicle+' · '+x.model+'</button></td><td class="money">'+x.value+'</td><td class="'+(x.state==='Overdue'?'overdue':'')+'">'+x.state+'</td></tr>').join('')+'</tbody></table>':'<div class="empty">No matching contracts in the pinned sample.</div>';
 document.getElementById('contract-inspector').innerHTML=r?'<aside class="inspector"><div class="inspector-copy"><div class="eyebrow">Contract / '+r.id+'</div><h2>'+r.model+'</h2><p>'+r.vehicle+' · '+r.state+'</p><strong class="rate">'+r.value+'</strong><p class="sub">'+r.date+'</p><button class="primary" data-closure="return" '+(r.id!=='R001'?'disabled':'')+'>Review return</button><button class="secondary" data-closure="archive" '+(r.id!=='R002'?'disabled':'')+'>Review archive</button><button class="secondary" data-closure="delete">Deletion eligibility</button></div></aside>':'<div class="empty">No contract selected.</div>';
}
rentals=function(){return header('Rental operations','Pinned fictional register · 13 November 2026')+'<div class="toolbar"><input id="contract-query" aria-label="Search contracts" placeholder="Rental ID or vehicle ID" value="'+safe(rentalQuery)+'"><select id="contract-filter" aria-label="Contract status">'+[['all','All'],['active','Active'],['returned','Returned'],['archived','Archived'],['history','History'],['overdue','Overdue'],['due today','Due today']].map(([k,v])=>'<option value="'+k+'" '+(k===rentalFilter?'selected':'')+'>'+v+'</option>').join('')+'</select></div><div class="fleet-layout"><section class="block"><h2>Rental register</h2><div id="contract-rows"></div></section><div id="contract-inspector"></div></div>'};
book=function(){let s=baseBook();if(step===2)s=s.replace('<div class="booking-actions">','<div class="closure-toolbar"><button class="secondary" data-closure="stale">Rehearse stale quote</button><button class="secondary" data-closure="failure">Rehearse failed write</button><button class="secondary" data-closure="receipt">Preview receipt layout</button></div><div class="booking-actions">');return s};
const labStages=['Quote','Confirm','Return','Archive','Retire'];
function lab(){
 return header('SQLite Lab','Isolated fictional lifecycle · Not primary application storage')+'<section class="block"><p class="eyebrow">C001 / Fixed lab illustration</p><h2>Five-step lifecycle rehearsal</h2><div class="stepbar">'+labStages.map((s,i)=>'<span class="step '+(i===labStep?'current':'')+'">'+(i+1)+' / '+s+'</span>').join('')+'</div><div class="notice">'+(labStep===5?'Illustrative sequence finished. No database exists in this browser prototype.':'Current rehearsal: '+labStages[labStep]+'. Native lab has separate temporary SQLite storage and no customer details.')+'</div><div class="booking-actions"><button class="secondary" data-closure="lab-reset">Reset rehearsal</button><button class="primary" data-closure="lab-next" '+(labStep===5?'disabled':'')+'>'+(labStep===5?'Finished':'Rehearse '+labStages[labStep])+'</button></div></section>';
}
drawNav=function(){baseNav();nav.insertAdjacentHTML('beforeend','<button data-page="lab" aria-label="SQLite Lab" '+(page==='lab'?'aria-current="page"':'')+'><svg viewBox="0 0 24 24" aria-hidden="true"><ellipse cx="12" cy="5" rx="8" ry="3"/><path d="M4 5v14c0 4 16 4 16 0V5M4 12c0 4 16 4 16 0"/></svg><span class="nav-label">SQLite Lab</span></button>')};
render=function(){if(page==='lab'){drawNav();view.innerHTML='<div class="view">'+lab()+'</div>';return}baseRender();if(page==='rentals')paintContracts()};
view.addEventListener('click',e=>{
 const b=e.target.closest('[data-closure],[data-contract]');if(!b||b.disabled)return;
 e.stopImmediatePropagation();
 if(b.dataset.contract){rentalSelected=b.dataset.contract;paintContracts();view.querySelector('[data-contract="'+rentalSelected+'"]').focus();return;}
 const a=b.dataset.closure;
 if(a==='illustration'){illustration=!illustration;render();view.querySelector('[data-closure=illustration]').focus();return;}
 if(a==='lab-reset'||a==='lab-next'){labStep=a==='lab-reset'?0:Math.min(5,labStep+1);render();const next=view.querySelector('[data-closure=lab-next]');(next.disabled?view.querySelector('[data-closure=lab-reset]'):next).focus();return;}
 const id=['return','archive','delete'].includes(a)?rentalSelected:selected;showClosure(a,id,b);
},true);
view.addEventListener('input',e=>{if(e.target.id==='contract-query'){rentalQuery=e.target.value;paintContracts()}});
view.addEventListener('change',e=>{if(e.target.id==='contract-filter'){rentalFilter=e.target.value;paintContracts()}});
// The existing booking Escape handler must not navigate behind an open modal.
document.addEventListener('keydown',e=>{if(e.key==='Escape'&&closureDialog.open){e.preventDefault();e.stopImmediatePropagation();closureDialog.close()}},true);
