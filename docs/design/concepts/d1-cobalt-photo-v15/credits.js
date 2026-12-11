/* Model reference attribution on the actual offline preview. */
const priorReference=openReference;
const baseReferenceNote=referenceDialog.querySelector('.reference-note').textContent;
openReference=function(id,trigger){
 priorReference(id,trigger);
 if(!referenceDialog.open)return;
 const note=referenceDialog.querySelector('.reference-note'),v=get(id),c=batch06Credits[v.asset];
 note.replaceChildren();
 if(!c){note.textContent=baseReferenceNote;return}
 note.append(document.createTextNode('Model reference, not the actual rental unit. Resized/re-encoded. Photo: '+c.creator+' · '));
 for(const [label,url] of [['Source',c.source_page],[c.licence,c.licence_url]]){
  const a=document.createElement('a');a.textContent=label;a.href=url;a.style.color='#b9d2ff';a.style.outlineOffset='2px';a.style.textDecoration='underline';note.append(a,document.createTextNode(' · '));
 }
 note.append(document.createTextNode('Image licence retained.'));
};
