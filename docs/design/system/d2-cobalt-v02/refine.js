/* Add accessible state semantics without changing the existing booking/controller rules. */
function d2BookingSemantics(){
 if(page!=='booking')return;
 view.querySelectorAll('.step').forEach(e=>{if(e.classList.contains('current'))e.setAttribute('aria-current','step');else e.removeAttribute('aria-current')});
 const heading=view.querySelector('.booking-layout section>h2');if(heading)heading.tabIndex=-1;
 const days=view.querySelector('#days');if(!days)return;
 if(!view.querySelector('#duration-error')){const hint=document.createElement('span');hint.id='duration-error';hint.className='field-error';hint.setAttribute('aria-live','polite');hint.hidden=true;days.after(hint)}
 days.setAttribute('aria-describedby','duration-error');d2DurationState(days);
}
function d2DurationState(days){const hint=view.querySelector('#duration-error');if(!hint)return;const invalid=!days.checkValidity();days.setAttribute('aria-invalid',String(invalid));hint.hidden=!invalid;hint.textContent=invalid?'Enter a whole number from 1 to 365 days.':'';}
const d2PreviousRender=render;render=function(){d2PreviousRender();d2BookingSemantics()};
view.addEventListener('input',e=>{if(e.target.id==='days')d2DurationState(e.target)});
let d2LastBookingStep=page==='booking'?step:null;
const d2PreviousOpenPage=openPage;
openPage=function(target,focus=true){
 const before=d2LastBookingStep;d2PreviousOpenPage(target,focus);
 if(target==='booking'&&before!==null&&before!==step&&focus&&!closureDialog.open&&!referenceDialog.open)view.querySelector('.booking-layout section>h2')?.focus({preventScroll:true});
 d2LastBookingStep=target==='booking'?step:null;
};
d2BookingSemantics();
