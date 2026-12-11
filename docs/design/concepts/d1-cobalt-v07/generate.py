"""Editable static D1 studies. No native code, transactions or external assets."""
from pathlib import Path
import base64, html, json
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[3]
OUT=HERE/'generated'
THEMES={
 'cobalt':('#F4F5F7','#101114','#FFFFFF','#E9EBEF','#DDE0E5','#111318','#535861','#174DAB','#FFFFFF','#992B39','#E2E4E9'),
 'obsidian':('#0C1218','#0A1015','#151F27','#202D37','#34444E','#F4F8F9','#AABBC4','#41E9B2','#092219','#FFD0A7','#D0DEE5'),
 'precision':('#F2F4F2','#FFFFFF','#FFFFFF','#E6ECE8','#D2DCD5','#142C27','#4D6159','#086447','#FFFFFF','#9A3A20','#4D6159'),
 'atelier':('#F5F0E7','#132823','#FFFCF5','#E8E2D6','#D7CDBB','#25382E','#526457','#14654A','#FFFFFF','#943B23','#EDF4EF')}
FILES={'logo':'docs/design/brand/references/rent_in_motion_precision_in_every_mile.png','C001':'assets/toyota_corolla.jpg','C002':'assets/ford_ranger.jpg','C003':'assets/hyundai_i20.jpg','C004':'assets/portfolio/suzuki_swift.jpg','C005':'assets/portfolio/kia_picanto.jpg','C006':'assets/portfolio/toyota_hilux.jpg'}
def assets():
    return {k:'data:image/'+('png' if v.endswith('.png') else 'jpeg')+';base64,'+base64.b64encode((ROOT/v).read_bytes()).decode() for k,v in FILES.items()}
def fleet_data():
    rows=[x.split('|') for x in (ROOT/'portfolio/vehicles.txt').read_text().splitlines()]
    rows=sorted([x for x in rows if len(x)>6 and x[1] in FILES],key=lambda x:x[1])
    assert len(rows)==6
    return rows
def esc(x): return html.escape(str(x))
def money(x): return 'R'+format(float(x),',.2f')
def name(v): return esc(v[2]+' '+v[3])
def btn(s,cls=''): return f'<button type="button" aria-disabled="true" class="{cls}">{esc(s)}</button>'
def label(s): return f'<div class="label">{esc(s)}</div>'
def panel(title,body,cls=''): return f'<section class="panel {cls}"><h2>{esc(title)}</h2>{body}</section>'
def photo(a,k): return f'<figure><img src="{a[k]}" alt="{k} model reference, not a unit photo"><figcaption>MODEL REFERENCE / NOT A UNIT PHOTO</figcaption></figure>'
def brand(a): return f'<div class="brand"><img src="{a["logo"]}" alt="Provisional RENTinMOTION identity"></div>'
def contracts(selected=False):
    return '<table><thead><tr><th>ID</th><th>Vehicle</th><th>Booked value</th><th>Status</th></tr></thead><tbody><tr class="'+('selected' if selected else '')+'"><td>R001</td><td>Ford Ranger · C002</td><td>R1,400.00</td><td class="warn">Overdue</td></tr><tr><td>R002</td><td>Toyota Corolla · C001</td><td>R900.00</td><td>Returned</td></tr></tbody></table>'
def overview(a,rows):
    metrics=''.join(f'<div class="metric">{label(l)}<strong>{v}</strong><small>{s}</small></div>' for l,v,s in [('TOTAL FLEET','131','All vehicles'),('AVAILABLE','130','99.2% ready'),('ACTIVE RENTALS','1','1 overdue'),('ACTIVE BOOKED','R1,400.00','Not revenue')])
    ready=panel('Fleet readiness','<div class="readiness"><strong>130</strong> / 131 <b>99.2% available</b></div><div class="track"><i></i></div>','ready')
    units=panel('Available units',''.join(f'<div class="unit"><small>{v[1]}</small><b>{name(v)}</b><span>{money(v[4])}/day</span></div>' for v in rows if v[1] in ('C001','C003','C004')),'available')
    urgent=panel('14 days overdue',photo(a,'C002')+label('ACTION REQUIRED')+'<b>R001 · Ford Ranger / C002</b><p>Expected 30 Oct 2026</p><p>Booked value <b>R1,400.00</b></p>'+btn('Review return','primary'),'urgent')
    return '<div class="overview"><div class="metrics">'+metrics+'</div>'+ready+panel('Recent contracts',contracts(),'contracts')+units+urgent+'</div>'
def cobalt_overview(a,rows):
    metrics=''.join(f'<div class="metric">{label(l)}<strong>{v}</strong><small>{sub}</small>{track}</div>' for l,v,sub,track in [
      ('TOTAL FLEET','131','All vehicles',''),('AVAILABLE','130','99.2% fleet readiness','<div class="track"><i></i></div>'),('ACTIVE RENTALS','1','1 overdue',''),('ACTIVE BOOKED','R1,400.00','Booked value · not revenue','')])
    recent=panel('Recent contracts','<p class="muted">Current and returned rental activity</p>'+contracts(),'contracts')
    units=panel('Available vehicles',''.join(f'<div class="unit"><small>{v[1]}</small><b>{name(v)}</b><span>{money(v[4])}/day</span></div>' for v in rows if v[1] in ('C001','C003','C004')),'available')
    urgent='<aside class="panel urgent"><div class="priority-label">PRIORITY / RETURN REQUIRED</div>'+photo(a,'C002')+'<div class="urgent-copy">'+label('R001 · C002')+'<h2>14 days overdue</h2><b>Ford Ranger</b><p>Expected return · 30 Oct 2026</p><div class="booked"><small>BOOKED VALUE</small><strong>R1,400.00</strong></div>'+btn('Review return  ›','primary')+'<small>Review the existing contract before confirming.</small></div></aside>'
    return '<div class="overview cobalt-overview"><div class="metrics">'+metrics+'</div><div class="operational">'+recent+units+'</div>'+urgent+'</div>'
def cobalt_nav(a,current):
    paths=['<rect x="3" y="3" width="7" height="7" rx="1"/><rect x="14" y="3" width="7" height="7" rx="1"/><rect x="3" y="14" width="7" height="7" rx="1"/><rect x="14" y="14" width="7" height="7" rx="1"/>','<path d="M3 13l3-7h12l3 7v6H3zM3 13h18M6 19v2m12-2v2M6 16h2m8 0h2"/>','<rect x="5" y="3" width="14" height="18" rx="2"/><path d="M8 8h8m-8 4h8m-8 4h5"/>','<ellipse cx="12" cy="5" rx="8" ry="3"/><path d="M4 5v14c0 4 16 4 16 0V5M4 12c0 4 16 4 16 0"/>']
    items=''.join(f'<span class="{"current" if i==current else ""}"><svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.6" stroke-linejoin="round" stroke-linecap="round">{paths[i]}</svg><b>{n}</b></span>' for i,n in enumerate(('Overview','Vehicles','Rentals','SQLite Lab')))
    return '<nav class="nav">'+brand(a)+'<div class="nav-caption">WORKSPACE</div>'+items+'<div class="nav-bottom"><div class="nav-caption">SESSION</div><b>Fictional demo</b><small>Operations workbench</small></div></nav>'
def toolbar(fleet):
    return '<div class="toolbar"><div class="field search">'+('Search ID, make or model' if fleet else 'Search rental ID or vehicle ID')+'</div>'+btn('All statuses ▾')+btn('ID ↑')+(btn('Gallery')+btn('Table')+btn('+ Add vehicle','primary') if fleet else btn('Active / history'))+'</div>'
def fleet(a,rows,w,mode):
    selected=mode!='table-empty'
    table=mode.startswith('table')
    count=6 if w==1500 or table else 4
    if table:
        body='<table><thead><tr><th>ID</th><th>Vehicle</th><th>Rate/day</th><th>Status</th></tr></thead><tbody>'+''.join(f'<tr class="{"selected" if selected and v[1]=="C001" else ""}"><td>{v[1]}</td><td>{name(v)}</td><td>{money(v[4])}</td><td>{"Rented" if v[5]=="1" else "Available"}</td></tr>' for v in rows)+'</tbody></table>'
    else:
        body='<div class="gallery">'+''.join(f'<article class="vehicle {"selected" if v[1]=="C001" else ""}">{photo(a,v[1])}<div class="details"><small>{v[1]} · Car</small><h3>{name(v)}</h3><b>{money(v[4])}/day</b><span class="{"warn" if v[5]=="1" else "accent"}">{"Rented" if v[5]=="1" else "Available"}</span></div></article>' for v in rows[:count])+'</div>'
    info=photo(a,'C001')+label('SELECTED VEHICLE')+'<h2>Toyota Corolla</h2><p>C001 · Car · 4 doors</p><strong class="rate">R450.00/day</strong><p class="accent">Available</p>'+btn('Start rental','primary')+btn('Change photo')+btn('Remove vehicle · locked','locked')+'<small>R002 rental history prevents removal.</small>' if selected else label('NO SELECTION')+'<h2>Choose a vehicle</h2><p>Select a row to inspect details.</p>'+btn('Start rental','locked')+btn('Change photo','locked')+btn('Remove vehicle','locked')
    return toolbar(True)+'<div class="workspace">'+panel('Fleet register' if table else 'Vehicle gallery',f'<p class="muted">131 records · {count} shown in this study · ID sorted</p>'+body,'list')+'<aside class="panel inspector">'+info+'</aside></div>'
def rentals(a):
    return toolbar(False)+'<div class="workspace">'+panel('Rental register',contracts(True)+'<p class="muted">2 fictional contracts · Active and returned history</p>','list')+'<aside class="panel inspector">'+photo(a,'C002')+label('R001 · ACTIVE / OVERDUE')+'<h2>Ford Ranger</h2><p>C002 · Demo Customer A</p><p>28 Oct → 30 Oct 2026 · 2 days</p><p class="warn">14 days overdue</p><strong class="rate">R1,400.00</strong><small>Booked value · not payment or revenue</small>'+btn('Review return','primary')+btn('Archive · active rental','locked')+btn('Delete · not archived','locked')+'</aside></div>'
def booking(a):
    fields=''.join(f'<div>{label(l)}<div class="field">{esc(v)}</div></div>' for l,v in [('VEHICLE','C001 · Toyota Corolla'),('CUSTOMER','Demo Customer C'),('PHONE (FICTIONAL)','0000000000'),('DURATION','2 days'),('START · READ ONLY','13 Nov 2026'),('EXPECTED RETURN','15 Nov 2026')])
    return '<div class="workspace">'+panel('New rental / quote review','<div class="formgrid">'+fields+'</div><p class="muted">Refresh the quote if vehicle, duration or session date changes.</p>'+btn('Cancel'),'list')+'<aside class="panel inspector">'+photo(a,'C001')+label('REVIEWED QUOTE · HYPOTHETICAL')+'<h2>R900.00</h2><p>2 days × R450.00/day</p><p>13 Nov → 15 Nov 2026</p><small>Booked value only. Confirm requires current availability and successful persistence.</small>'+btn('Confirm rental','primary')+'</aside></div>'
def return_review(a):
    return '<div class="workspace">'+panel('Review return / R001',label('CONTRACT')+'<h2>Ford Ranger · C002</h2><div class="formgrid"><div>'+label('START')+'<div class="field">28 Oct 2026</div></div><div>'+label('EXPECTED RETURN')+'<div class="field">30 Oct 2026</div></div><div>'+label('REVIEW DATE · FICTIONAL')+'<div class="field">13 Nov 2026</div></div><div>'+label('BOOKED VALUE')+'<div class="field">R1,400.00</div></div></div><p class="warn">14 days overdue on comparison date.</p><p>On successful return, C002 becomes available and R001 remains in returned history. No late fee or payment is inferred.</p>'+btn('Cancel'),'list')+'<aside class="panel inspector">'+photo(a,'C002')+label('CONFIRMATION REQUIRED')+'<h2>Return vehicle</h2><p>Confirm only after reviewing the selected contract and current state. A failed write does not issue a receipt or change availability.</p>'+btn('Confirm return','primary')+'</aside></div>'
def lab():
    steps=[('01','Preview 3 days','READY'),('02','Confirm booking','Locked'),('03','Return rental','Locked'),('04','Archive rental','Locked'),('05','Retire vehicle','Locked')]
    flow='<div class="labflow">'+''.join('<div>'+label(n)+'<b>'+s+'</b><small>'+v+'</small>'+btn(s,'primary' if i==0 else 'locked')+'</div>' for i,(n,s,v) in enumerate(steps))+'</div>'
    stats='<div class="labmetrics"><div><strong>1</strong><small>Total</small></div><div><strong>1</strong><small>Available</small></div><div><strong>0</strong><small>Active</small></div><div><strong>0</strong><small>History</small></div></div>'
    return '<div class="lab">'+panel('Isolated fictional SQLite Lab',label('READY · TEMPORARY SAMPLE ONLY')+'<p>Separate from the main fleet. Sample data resets on exit. No arbitrary SQL or customer information.</p>'+flow,'labintro')+'<div class="workspace">'+panel('Sample fleet',stats+'<div class="toolbar"><div class="field search">Search fleet</div>'+btn('All / Available / Unavailable')+'</div><table><thead><tr><th>ID</th><th>Vehicle</th><th>Rate/day</th><th>Status</th></tr></thead><tbody><tr><td>C001</td><td>Toyota Corolla</td><td>R450.00</td><td>Available</td></tr></tbody></table>','list')+panel('Sample rentals',label('ACTIVE BOOKED VALUE')+'<h2>R0.00</h2><div class="toolbar"><div class="field search">Search rentals</div>'+btn('All / Active / History')+'</div><p>No sample rental issued.</p><small>Read-only projection; lifecycle controls are gated by the controller.</small>','inspector')+'</div></div>'
def states():
    return '<div class="states">'+''.join(panel(t,'<p>'+esc(d)+'</p>'+b) for t,d,b in [
    ('Stale quote','Vehicle, date or duration changed. Review a fresh quote.',btn('Refresh quote','primary')+btn('Confirm rental','locked')),
    ('Write failure','Rental not saved. No receipt issued. Existing data remains intact.',btn('Return to review','primary')),
    ('Receipt · hypothetical','Only show after successful persistence, with actual returned rental ID.',btn('Close receipt')),
    ('No results','No vehicles match filters. Clear selection and inspector.',btn('Clear filters','primary')),
    ('Focus / selection','Focus is distinct from selection. Escape cancels dialogs.',btn('Focused action','focused')),
    ('Returned / archived','R002 may be reviewed for archive; deletion needs archive and separate confirmation.',btn('Review archive')+btn('Delete · not archived','locked'))])+'</div>'
CSS="""
*{box-sizing:border-box}html,body{margin:0;width:100%;height:100%;font:14px Arial,sans-serif;background:var(--bg);color:var(--ink)}body{display:grid;grid-template-rows:30px 1fr 28px;overflow:hidden}header,footer{display:flex;align-items:center;justify-content:space-between;padding:0 18px;background:var(--panel);color:var(--muted);font-size:11px;border-bottom:1px solid var(--line)}footer{border-top:1px solid var(--line);border-bottom:0}.shell{display:grid;grid-template-columns:var(--rail) minmax(0,1fr);min-height:0}.nav{background:var(--shell);color:var(--nav);display:flex;flex-direction:column;gap:9px;padding:14px 10px}.nav span{padding:12px 5px;font-weight:700;border-radius:5px}.nav .current{background:#29483B;color:#B9FFDF}.precision .shell{grid-template-columns:1fr;grid-template-rows:56px 1fr}.precision .nav{flex-direction:row;align-items:center;padding:4px 20px;gap:20px;border-bottom:1px solid var(--line)}.precision .nav .current{background:var(--soft);color:var(--accent)}.brand{width:170px;height:44px;position:relative;overflow:hidden;background:#0C1014;border-radius:5px;flex-shrink:0}.brand img{position:absolute;width:194px;left:-12px;top:-44px}.obsidian .nav .brand,.heading .brand{display:none}.obsidian .heading .brand{display:block}.main{display:flex;flex-direction:column;padding:16px 22px;gap:10px;min-width:0;min-height:0;overflow:hidden}.heading{display:flex;justify-content:space-between;align-items:center;gap:10px}.identity{display:flex;align-items:center;gap:12px}.heading h1{font-size:30px;margin:0;letter-spacing:-.6px}.heading p{margin:4px 0 0;color:var(--muted);font-size:12px}.panel{padding:14px;border:1px solid var(--line);background:var(--panel);border-radius:8px;min-width:0;min-height:0}h2{font-size:19px;margin:0 0 10px}h3{font-size:15px;margin:3px 0 5px}p{margin:6px 0;line-height:1.4}small,.muted{color:var(--muted);line-height:1.4}.label{font-size:11px;font-weight:700;letter-spacing:.6px;color:var(--muted);line-height:1.4}.accent{color:var(--accent);font-weight:700}.warn{color:var(--warn);font-weight:700}.overview{display:grid;grid-template-columns:minmax(0,1.5fr) minmax(0,1fr);grid-template-rows:auto auto auto 1fr;gap:9px;flex:1;min-height:0}.metrics{grid-column:1/-1;display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:7px}.metric{padding:8px 10px;background:var(--panel);border:1px solid var(--line);border-radius:7px}.metric strong{display:block;font-size:26px;margin:3px 0;white-space:nowrap;font-variant-numeric:tabular-nums}.metric:last-child strong{font-size:22px}.ready{grid-column:1;grid-row:2}.contracts{grid-column:1;grid-row:3}.available{grid-column:1;grid-row:4;align-self:start}.urgent{grid-column:2;grid-row:2/5;align-self:start;display:flex;flex-direction:column;gap:6px}.urgent h2{font-size:24px}.obsidian .overview .ready{grid-row:1;grid-column:1}.obsidian .overview .metrics{grid-row:2;grid-column:1;grid-template-columns:repeat(2,minmax(0,1fr))}.obsidian .overview .urgent{grid-row:1/5}.obsidian .overview .metric strong{font-size:22px}.atelier .overview{grid-template-columns:minmax(0,1fr) minmax(0,1.5fr)}.atelier .overview .urgent{grid-row:2/5;grid-column:1}.atelier .overview .ready,.atelier .overview .contracts,.atelier .overview .available{grid-column:2}.readiness strong{font-size:32px}.readiness b{float:right;color:var(--accent)}.track{background:var(--soft);height:6px;margin-top:5px;border-radius:3px}.track i{display:block;background:var(--accent);width:99.2%;height:100%;border-radius:3px}.unit{display:grid;grid-template-columns:42px 1fr auto;gap:6px;padding:4px 0;border-top:1px solid var(--line);font-size:13px}table{width:100%;border-collapse:collapse;text-align:left;font-size:14px;font-variant-numeric:tabular-nums}th{font-size:11px;color:var(--muted);text-transform:uppercase}td,th{padding:8px 4px;border-bottom:1px solid var(--line)}td:nth-child(3),th:nth-child(3){text-align:right}td:last-child,th:last-child{padding-left:8px}figure{margin:0;border-radius:5px;overflow:hidden;background:var(--soft)}figure img{display:block;width:100%;height:136px;object-fit:cover}figcaption{padding:5px 6px;background:#10171C;color:#E1E8EB;font-size:10px;line-height:1.2}.urgent figure img{height:125px}.toolbar{display:flex;align-items:center;gap:7px;flex-wrap:wrap}.field,button{font:inherit;padding:9px 11px;border:1px solid var(--line);background:var(--panel);color:var(--ink);border-radius:5px;min-height:36px}button{font-weight:700}button.primary{background:var(--accent);color:var(--on);border-color:var(--accent)}button.locked{border-style:dashed;color:var(--muted)}button:focus-visible,.focused{outline:3px solid var(--accent);outline-offset:3px}.search{flex:1;min-width:140px;color:var(--muted)}.workspace{display:grid;grid-template-columns:minmax(0,1fr) minmax(250px,30%);gap:12px;flex:1;min-height:0}.atelier .workspace{grid-template-columns:minmax(0,1fr) minmax(250px,33%)}.list,.inspector{overflow:auto}.gallery{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:9px}.vehicle{border:1px solid var(--line);border-radius:6px;overflow:hidden;min-width:0}.vehicle.selected,tr.selected{outline:2px solid var(--accent);outline-offset:-2px;background:var(--soft)}.vehicle figure img{height:112px}.details{padding:8px;display:grid;gap:3px}.details span{font-size:12px}.inspector{display:flex;flex-direction:column;gap:8px}.inspector h2,.inspector p{margin:0}.inspector .rate{font-size:24px}.inspector button{width:100%}.formgrid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:15px}.formgrid .field{margin-top:5px}.states{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:14px}.states .panel{display:flex;flex-direction:column;gap:8px}.states .panel p{flex:1}
@media(max-width:1280px){.main{padding:10px 14px;gap:8px}.heading h1{font-size:25px}.panel{padding:10px}.gallery{grid-template-columns:repeat(2,minmax(0,1fr))}.vehicle figure img{height:85px}.inspector figure img{height:95px}.inspector{gap:6px}.urgent figure img{height:110px}.metric strong{font-size:23px}.metric:last-child strong{font-size:20px}.overview{gap:7px}h2{font-size:17px;margin-bottom:6px}td,th{padding:6px 4px}.unit{font-size:12px}.atelier .nav .brand{width:130px}.atelier .nav .brand img{width:149px;left:-9px;top:-32px}.nav span{padding:9px 5px}}
@media(max-width:1024px){.atelier .nav .brand{display:none}.atelier .heading .brand{display:block;width:140px}.atelier .heading .brand img{width:159px;left:-10px;top:-35px}.heading h1{font-size:22px}.heading p{font-size:11px}.metric strong{font-size:21px}.metric:last-child strong{font-size:18px}.label{font-size:10px}.metric small{font-size:11px}.panel{padding:8px}.urgent h2{font-size:20px}.urgent figure img{height:90px}.workspace,.atelier .workspace{grid-template-columns:minmax(0,1fr) minmax(220px,31%)}.toolbar{gap:4px}.toolbar button{padding:7px;font-size:12px}.search{min-width:120px;font-size:12px}.vehicle figure img{height:75px}.inspector figure img{height:83px}.inspector button{padding:7px;min-height:31px}table{font-size:13px}.precision .nav{gap:10px}.obsidian .heading .brand{width:140px}.obsidian .heading .brand img{width:159px;left:-10px;top:-35px}}

/* v0.6 visual correction: full model image, visible compact card content, contextual hierarchy. */
figure img{object-fit:contain;background:var(--soft)}
.vehicle figure img{height:166px}.inspector figure img{height:198px}
.inspector .rate{font-size:30px}.vehicle .details{padding:12px;gap:4px}.vehicle .details h3{font-size:17px}
.precision .vehicle .details{grid-template-columns:minmax(0,1fr) auto;align-items:baseline}
.precision .vehicle .details small,.precision .vehicle .details h3{grid-column:1/-1}
.atelier .vehicle{border-radius:10px}.atelier .vehicle .details{padding:14px}
.lab{display:flex;flex-direction:column;gap:12px;min-height:0;flex:1}
.labflow{display:grid;grid-template-columns:repeat(5,minmax(0,1fr));gap:10px;margin-top:12px}
.labflow>div{display:grid;gap:7px;padding:10px;border:1px solid var(--line);border-radius:6px}
.labmetrics{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:12px;margin:12px 0}
.labmetrics strong{font-size:28px;display:block}
.list{scrollbar-gutter:stable}.inspector{scrollbar-gutter:stable}
@media(max-width:1280px){
.vehicle figure img{height:120px}.vehicle .details,.atelier .vehicle .details{padding:8px;gap:2px}.vehicle .details h3{font-size:15px}.inspector figure img{height:132px}
}
@media(max-width:1024px){
.gallery{gap:7px}.vehicle{display:grid;grid-template-columns:43% minmax(0,1fr);align-items:stretch;min-height:138px}.vehicle figure{display:flex;flex-direction:column;border-radius:0}.vehicle figure img{height:100px;flex:1;min-height:0}.vehicle figcaption{font-size:9px;line-height:1.1;padding:5px}.vehicle .details,.atelier .vehicle .details{display:flex;flex-direction:column;justify-content:center;gap:3px;padding:8px}.vehicle .details h3{font-size:14px;line-height:1.15}.vehicle .details b{font-size:12px}.inspector figure img{height:95px}.inspector .rate{font-size:24px}.inspector small{font-size:11px}
}

/* Correct the six v0.6 gallery failures without weakening the visibility checks. */
@media(min-width:1281px){.vehicle figure img{height:112px}.vehicle .details,.atelier .vehicle .details{padding:9px;gap:2px}.vehicle .details h3{font-size:15px}.list>p{margin:4px 0 10px}}
@media(min-width:1025px) and (max-width:1280px){.vehicle figure img{height:76px}.vehicle .details,.atelier .vehicle .details{padding:6px;gap:1px}.vehicle .details h3{font-size:14px;margin:2px 0}.list>p{margin:4px 0 7px}.gallery{gap:7px}}
/* Focused owner-led monochrome concept. */
.cobalt .main{padding:24px 28px;gap:16px}
.cobalt .heading{padding-bottom:12px;border-bottom:1px solid var(--line)}
.cobalt .heading h1{font-size:36px;font-weight:650;letter-spacing:-1.2px}
.cobalt .heading p{font-size:13px}
.cobalt .nav{padding:20px 14px;gap:7px}
.cobalt .nav .brand{width:190px;height:62px;margin:1px auto 21px;background:#0C1014}
.cobalt .nav .brand img{width:217px;left:-13px;top:-45px}
.cobalt .nav-caption{font-size:10px;font-weight:700;letter-spacing:1.5px;color:#ADB0B7;padding:6px 9px}
.cobalt .nav span{display:flex;align-items:center;gap:13px;padding:13px 12px;color:#CDD0D6;border:1px solid transparent;border-left:3px solid transparent;border-radius:5px;font-size:14px}
.cobalt .nav span b{font-weight:500}
.cobalt .nav .current{background:#23262D;border-color:#30343D;border-left-color:#397AF0;color:#FFFFFF}
.cobalt .nav .current b{font-weight:700}
.cobalt .nav-bottom{margin-top:auto;border-top:1px solid #34363B;padding:15px 8px 0;display:grid;gap:5px;color:#E2E4E9}
.cobalt .nav-bottom .nav-caption{padding:0}
.cobalt .nav-bottom small{color:#ADB0B7}
.cobalt .panel,.cobalt .metric{border-radius:6px;box-shadow:0 1px 2px #11131808}
.cobalt .panel{padding:18px}
.cobalt .metric{padding:14px 16px;min-width:0}
.cobalt .metric strong{font-size:36px;letter-spacing:-1px;margin:4px 0}
.cobalt .metric:last-child strong{font-size:29px}
.cobalt .metric .track{margin-top:9px;height:4px}
.cobalt .cobalt-overview{grid-template-columns:minmax(0,1.6fr) minmax(0,1fr);grid-template-rows:auto minmax(0,1fr);gap:16px}
.cobalt .operational{display:flex;flex-direction:column;gap:16px;min-width:0;min-height:0}
.cobalt .operational .contracts,.cobalt .operational .available{flex:1;width:100%}
.cobalt .urgent{grid-row:2;grid-column:2;align-self:stretch;gap:0;padding:0;background:#15171B;color:#FFFFFF;border:1px solid #15171B;overflow:hidden}
.cobalt .priority-label{font-size:11px;letter-spacing:1.3px;font-weight:700;color:#DFE2E9;padding:16px 17px 12px}
.cobalt .urgent figure{border-radius:0;background:#E7E9ED;margin:0 16px}
.cobalt .urgent figure img{height:175px;background:#E7E9ED;object-fit:contain}
.cobalt .urgent figcaption{font-size:9px;background:#27292E}
.cobalt .urgent-copy{padding:16px 17px;display:flex;flex-direction:column;gap:5px;flex:1;min-height:0}
.cobalt .urgent-copy .label,.cobalt .urgent-copy small{color:#BFC4CD}
.cobalt .urgent-copy h2{font-size:30px;letter-spacing:-.6px;margin:0;color:white}
.cobalt .urgent-copy p{color:#D0D4DA;margin:1px 0}
.cobalt .urgent-copy .booked{display:flex;justify-content:space-between;align-items:baseline;border-top:1px solid #393D45;margin-top:6px;padding:10px 0}
.cobalt .urgent-copy .booked strong{font-size:20px}
.cobalt .urgent-copy button{margin-top:auto;width:100%}
.cobalt .unit{padding:12px 0}
.cobalt td,.cobalt th{padding:12px 5px}
.cobalt .inspector{background:#15171B;color:white;border-color:#15171B}
.cobalt .inspector .label,.cobalt .inspector small{color:#C5CAD4}
.cobalt .inspector .accent{color:#9BC3FF}
.cobalt .inspector .warn{color:#FFC2CA}
.cobalt .inspector button:not(.primary){background:#23262D;color:#E6E8EC;border-color:#626874}
.cobalt .inspector button.locked{color:#C5CAD4}
.cobalt .inspector .field{background:#23262D;color:white}
.cobalt .vehicle.selected,.cobalt tr.selected{background:#EDF3FE}
.cobalt .vehicle .details{padding:9px;gap:3px}
.cobalt .vehicle .details span{font-weight:600}
.cobalt .vehicle .details .accent{color:#176348}
.cobalt .workspace{grid-template-columns:minmax(0,1fr) minmax(255px,31%)}
.cobalt .vehicle figure img{height:112px}
.cobalt .inspector figure img{height:170px}
.cobalt .toolbar button,.cobalt .toolbar .field{min-height:40px}
.cobalt .formgrid{gap:20px}
@media(max-width:1280px){
.cobalt .main{padding:14px 16px;gap:9px}.cobalt .heading{padding-bottom:8px}.cobalt .heading h1{font-size:29px}.cobalt .heading p{font-size:12px}.cobalt .nav{padding:15px 9px}.cobalt .nav span{padding:11px 7px;gap:9px;font-size:13px}.cobalt .nav .brand{width:145px;height:50px;margin-bottom:14px}.cobalt .nav .brand img{width:166px;left:-10px;top:-35px}.cobalt .metric{padding:9px 11px}.cobalt .metric strong{font-size:28px}.cobalt .metric:last-child strong{font-size:22px}.cobalt .panel{padding:11px}.cobalt .cobalt-overview{gap:10px}.cobalt .operational{gap:10px}.cobalt .unit{padding:7px 0}.cobalt td,.cobalt th{padding:8px 4px}.cobalt .priority-label{padding:10px 12px}.cobalt .urgent{padding:0}.cobalt .urgent figure{margin:0 12px}.cobalt .urgent figure img{height:108px}.cobalt .urgent-copy{padding:10px 12px;gap:4px}.cobalt .urgent-copy h2{font-size:24px}.cobalt .urgent-copy .booked{padding:6px 0;margin-top:3px}.cobalt .vehicle figure img{height:77px}.cobalt .vehicle .details{padding:6px;gap:2px}.cobalt .inspector figure img{height:100px}.cobalt .toolbar button,.cobalt .toolbar .field{min-height:35px}
}
@media(max-width:1024px){
.cobalt .main{padding:10px 12px;gap:8px}.cobalt .heading h1{font-size:24px}.cobalt .nav .brand{width:126px;height:45px}.cobalt .nav .brand img{width:146px;left:-10px;top:-31px}.cobalt .nav span{gap:6px;font-size:12px;padding:9px 4px}.cobalt .nav span svg{width:19px;height:19px;flex-shrink:0}.cobalt .metric{padding:8px}.cobalt .metric strong{font-size:24px}.cobalt .metric:last-child strong{font-size:19px}.cobalt .metric small{font-size:11px}.cobalt .cobalt-overview{grid-template-columns:minmax(0,1.4fr) minmax(0,1fr)}.cobalt .urgent-copy h2{font-size:20px}.cobalt .urgent-copy .booked strong{font-size:16px}.cobalt .urgent-copy .booked small{font-size:9px}.cobalt .urgent figure img{height:90px}.cobalt .priority-label{font-size:9px}.cobalt .panel{padding:9px}.cobalt .urgent{padding:0}.cobalt .unit{padding:5px 0}.cobalt td,.cobalt th{padding:6px 3px}.cobalt .workspace{grid-template-columns:minmax(0,1fr) minmax(218px,31%)}.cobalt .vehicle{min-height:125px;grid-template-columns:40% minmax(0,1fr)}.cobalt .vehicle figure img{height:80px}.cobalt .vehicle .details{padding:5px}.cobalt .vehicle .details h3{font-size:13px}.cobalt .inspector figure img{height:85px}.cobalt .toolbar button,.cobalt .toolbar .field{min-height:32px}
}
"""
def generate():
    a,rows=assets(),fleet_data()
    OUT.mkdir(exist_ok=True)
    manifest=[]
    for theme,colors in THEMES.items():
        for kind,w,h in [('overview',1500,860),('overview',1280,720),('overview',1024,660),('fleet',1500,860),('fleet',1280,720),('fleet',1024,660),('rentals',1500,860),('rentals',1280,720),('rentals',1024,660),('booking',1500,860),('table',1500,860),('table-empty',1500,860),('states',1500,860),('return-review',1500,860),('lab',1500,860)]:
            if theme!='cobalt' and not (kind=='fleet' and w in (1500,1280)): continue
            title={'overview':{'cobalt':'Fleet overview','obsidian':'Operations control','precision':'Fleet overview','atelier':'Operations atelier'}[theme],'fleet':'Fleet management','rentals':'Rental operations','booking':'Booking review','table':'Fleet register','table-empty':'Fleet register','states':'Operational state studies','return-review':'Return review','lab':'SQLite Lab'}[kind]
            rail=(236 if w==1500 else 176 if w==1280 else 148) if theme=='cobalt' else 0 if theme=='precision' else 104 if theme=='obsidian' else 220 if w==1500 else 156 if w==1280 else 96
            variables=';'.join('--'+k+':'+v for k,v in zip(('bg','shell','panel','soft','line','ink','muted','accent','on','warn','nav'),colors))+';--rail:'+str(rail)+'px'
            current=3 if kind=='lab' else 0 if kind=='overview' else 1 if kind in ('fleet','table','table-empty') else 2
            nav=cobalt_nav(a,current) if theme=='cobalt' else '<nav class="nav">'+brand(a)+''.join(f'<span class="{"current" if i==current else ""}">{n}</span>' for i,n in enumerate(('Overview','Vehicles','Rentals','SQLite Lab')))+'</nav>'
            content=(cobalt_overview(a,rows) if theme=='cobalt' else overview(a,rows)) if kind=='overview' else rentals(a) if kind=='rentals' else booking(a) if kind=='booking' else states() if kind=='states' else return_review(a) if kind=='return-review' else lab() if kind=='lab' else fleet(a,rows,w,kind)
            page=f'<!doctype html><html lang="en"><meta charset="utf-8"><title>{theme} {title}</title><style>{CSS}</style><body class="{theme}" style="{variables}"><header><span>RENTinMOTION / Operations workbench</span><span>−　□　×</span></header><div class="shell">{nav}<main class="main"><div class="heading"><div class="identity">{brand(a)}<div><h1>{title}</h1><p>13 November 2026 · Fixed fictional comparison</p></div></div>{btn("+ New rental","primary")}</div>{content}</main></div><footer><span>FICTIONAL DEMO · Static concept · No transactions</span><span>PROVISIONAL / {theme.upper()} / v0.7</span></footer></body></html>'
            key=f'{theme}-{kind}-{w}'
            (OUT/(key+'.html')).write_text(page,encoding='utf-8')
            manifest.append(dict(name=key,theme=theme,kind=kind,width=w,height=h))
    (OUT/'manifest.json').write_text(json.dumps(manifest,indent=2)+'\n')
    return manifest
if __name__=='__main__': print('Generated',len(generate()),'static design frames')
