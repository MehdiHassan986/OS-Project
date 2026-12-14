const $=id=>document.getElementById(id);

function csv(text){return text.split(',').map(v=>Number(v.trim())).filter(Number.isFinite)}
function rows(text){return text.trim().split(/\n+/).map(r=>r.split(',').map(v=>Number(v.trim()))).filter(r=>r.length&&r.every(Number.isFinite))}
function htmlEsc(v){return String(v).replace(/[&<>"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]))}

// Add course navigation and sections
function addCourseShell(){
  const nav=document.querySelector('.sidebar nav');
  const extras=[['hardware','Hardware & OS'],['process','Process & IPC'],['threads','Threads'],['memoryAllocation','Memory Allocation'],['deadlock','RAG & Deadlock'],['sync','Synchronization']];
  extras.forEach(([id,label])=>{const b=document.createElement('button');b.className='nav-btn';b.dataset.view=id;b.textContent=label;nav.appendChild(b)});
  const main=document.querySelector('main');
  main.insertAdjacentHTML('beforeend',`
  <section id="hardware" class="view"><div class="course-grid"><article class="panel"><p class="eyebrow">Computer System</p><h2>Hardware Configuration</h2><div class="field-row"><label>Execution Mode<select id="hwMode"><option>KERNEL_MODE</option><option>USER_MODE</option></select></label><label>CPU Cores<input id="hwCores" type="number" value="2" min="1" max="64"></label></div><div class="field-row"><label>Timer Interval (ticks)<input id="hwTimer" type="number" value="10" min="1"></label><label>I/O Method<select id="hwIO"><option>Polling</option><option>Interrupt-Driven</option><option>DMA</option></select></label></div><button class="primary" id="runHardware">Run Bootstrap</button></article><article class="panel"><p class="eyebrow">Result</p><h2>CPU / Interrupt Trace</h2><div id="hwTrace"></div></article></div></section>
  <section id="process" class="view"><div class="course-grid"><article class="panel"><p class="eyebrow">Process Management</p><h2>PCB Table</h2><table class="input-table" id="pcbTable"><thead><tr><th>PID</th><th>PPID</th><th>State</th><th>Arrival</th><th>Burst</th><th>Priority</th><th>Memory Limit</th></tr></thead><tbody></tbody></table><button class="secondary" id="addPcb">Add Process</button><button class="primary" id="runFork">Fork Selected</button></article><article class="panel"><p class="eyebrow">Lifecycle & IPC</p><h2>Process Tree</h2><div id="processTree" class="trace-list"></div><div class="field-row"><label>IPC Method<select id="ipcMethod"><option>Shared Memory</option><option>Message Queue</option><option>Pipe</option></select></label><label>Message<input id="ipcMessage" value="Hello OS"></label></div><button class="primary" id="sendIpc">Send IPC Message</button><div id="ipcTrace"></div></article></div></section>
  <section id="threads" class="view"><div class="course-grid"><article class="panel"><p class="eyebrow">Thread Management</p><h2>Thread Model</h2><div class="field-row"><label>Model<select id="threadModel"><option>Many-to-One</option><option>One-to-One</option><option>Many-to-Many</option></select></label><label>Threads<input id="threadCount" type="number" value="5" min="1" max="20"></label></div><label>Worker tasks (comma separated)<input id="threadTasks" value="Read,Compute,Write,Join,Exit"></label><button class="primary" id="runThreads">Create Thread Pool</button></article><article class="panel"><p class="eyebrow">TCB Table</p><h2>Threads</h2><div id="threadTrace"></div></article></div></section>
  <section id="memoryAllocation" class="view"><div class="course-grid"><article class="panel"><p class="eyebrow">Contiguous Allocation</p><h2>Memory Partitions</h2><div class="field-row"><label>Total Memory<input id="memTotal" type="number" value="100" min="1"></label><label>Fit<select id="fitPolicy"><option>First-Fit</option><option>Best-Fit</option><option>Worst-Fit</option></select></label></div><label>Requests (size,comma separated)<input id="memRequests" value="20,10,30,15"></label><button class="primary" id="runMemory">Allocate</button><div id="memoryMap"></div></article><article class="panel"><p class="eyebrow">Address Translation</p><h2>Base / Limit</h2><div class="field-row"><label>Base<input id="baseReg" type="number" value="1000"></label><label>Limit<input id="limitReg" type="number" value="500"></label></div><label>Logical Address<input id="logicalAddress" type="number" value="350"></label><button class="primary" id="runAddress">Translate</button><div id="addressTrace"></div></article><article class="panel"><p class="eyebrow">Dynamic Heap</p><h2>Simulated Arena</h2><div class="field-row"><label>Arena Size<input id="arenaSize" type="number" value="64"></label><label>Operations<textarea id="heapOps">malloc,16
malloc,12
free,0
calloc,2,8
realloc,1,20</textarea></label></div><button class="primary" id="runHeap">Run Allocator</button><div id="heapTrace"></div></article></section>
  <section id="deadlock" class="view"><div class="course-grid"><article class="panel"><p class="eyebrow">RAG / Deadlock Detection</p><h2>Resource Allocation Graph</h2><label>Edges (process-resource format)<input id="ragEdges" value="P0-R0,P0-R1,P1-R1,P2-R0,P2-R2"></label><button class="primary" id="runRag">Detect Cycle / Knot</button><div id="ragTrace"></div></article><article class="panel"><p class="eyebrow">Victim & Recovery</p><h2>Deadlock Recovery</h2><label>Processes (PID:allocated:max)<textarea id="recoveryRows">P0:5,10
P1:8,12
P2:3,9
P3:9,15</textarea></label><label>Victim Policy<select id="victimPolicy"><option>Lowest Allocation</option><option>Lowest Priority</option><option>Highest Progress</option></select></label><button class="primary" id="runRecovery">Select Victim</button><div id="recoveryTrace"></div></article></div></section>
  `);

  setupNavigation();
  setupHardware(); setupProcess(); setupThreads(); setupMemory(); setupRag();
}

function setupNavigation(){
  document.querySelectorAll('.nav-btn').forEach(b=>b.onclick=()=>{
    document.querySelectorAll('.nav-btn').forEach(x=>x.classList.remove('active'));
    document.querySelectorAll('.view').forEach(v=>v.classList.remove('active'));
    b.classList.add('active'); const view=$(b.dataset.view); if(view)view.classList.add('active');
    if($('pageTitle'))$('pageTitle').textContent=b.textContent;
  });
}

function setupHardware(){
  $('runHardware').onclick=()=>{
    const cores=Number($('hwCores').value); const mode=$('hwMode').value; const io=$('hwIO').value;
    $('hwTrace').innerHTML=`<div class="trace-list"><div class="trace-item"><b>BOOT</b>: Power-on → BIOS → Kernel load → CPU core pool</div><div class="trace-item"><b>Mode</b>: ${mode}</div><div class="trace-item"><b>CPU</b>: ${cores} ${cores===1?'uniprocessor':'SMP cores'}</div><div class="trace-item"><b>I/O</b>: ${io} ${io==='Polling'?'uses repeated CPU status checks':io==='Interrupt-Driven'?'uses controller interrupt on completion':'uses DMA controller with minimal CPU transfer'}</div><div class="trace-item"><b>Timer</b>: interrupt every ${$('hwTimer').value} ticks</div></div>`;
  };
}

let pcbData=[{pid:1,ppid:0,state:'READY',arrival:0,burst:8,priority:2,limit:1024},{pid:2,ppid:1,state:'READY',arrival:1,burst:4,priority:1,limit:512},{pid:3,ppid:1,state:'NEW',arrival:2,burst:9,priority:3,limit:768}];
let selectedPcb=1;
function setupProcess(){
  function render(){
    $('pcbTable').querySelector('tbody').innerHTML=pcbData.map(p=>`<tr><td>P${p.pid}</td><td>${p.ppid||'—'}</td><td><select class="pcb-state"><option ${p.state==='NEW'?'selected':''}>NEW</option><option ${p.state==='READY'?'selected':''}>READY</option><option ${p.state==='RUNNING'?'selected':''}>RUNNING</option><option ${p.state==='WAITING'?'selected':''}>WAITING</option><option ${p.state==='TERMINATED'?'selected':''}>TERMINATED</option></select></td><td>${p.arrival}</td><td>${p.burst}</td><td>${p.priority}</td><td>${p.limit}</td></tr>`).join('');
    document.querySelectorAll('.pcb-state').forEach((select,i)=>select.onchange=e=>pcbData[i].state=e.target.value);
    $('processTree').innerHTML=pcbData.map(p=>`<div class="trace-item"><b>P${p.pid}</b> → PPID ${p.ppid||'—'} | ${p.state} | arrival ${p.arrival}, burst ${p.burst}</div>`).join('');
  }
  render();
  $('addPcb').onclick=()=>{const next=Math.max(...pcbData.map(p=>p.pid))+1;pcbData.push({pid:next,ppid:1,state:'NEW',arrival:pcbData.length+1,burst:5,priority:2,limit:512});render()};
  $('runFork').onclick=()=>{const parent=pcbData.find(p=>p.pid===selectedPcb)||pcbData[0];const child={pid:Math.max(...pcbData.map(p=>p.pid))+1,ppid:parent.pid,state:'NEW',arrival:parent.arrival,burst:parent.burst,priority:parent.priority,limit:parent.limit};pcbData.push(child);render();$('processTree').insertAdjacentHTML('afterbegin',`<div class="trace-item"><b>fork()</b>: P${parent.pid} created P${child.pid}</div>`)};
  $('sendIpc').onclick=()=>{$('ipcTrace').innerHTML=`<div class="trace-item"><b>${$('ipcMethod').value}</b>: Sender → “${htmlEsc($('ipcMessage').value)}” → Receiver</div>`};
}

function setupThreads(){
  $('runThreads').onclick=()=>{const count=Number($('threadCount').value);const tasks=$('threadTasks').value.split(',').map(v=>v.trim()).filter(Boolean);let html='<table class="input-table"><thead><tr><th>TID</th><th>TCB State</th><th>Task</th><th>Stack</th><th>Result</th></tr></thead><tbody>';for(let i=1;i<=count;i++)html+=`<tr><td>T${i}</td><td>READY → RUNNING</td><td>${htmlEsc(tasks[(i-1)%tasks.length]||'Worker')}</td><td>Per-thread</td><td>Joined</td></tr>`;html+='</tbody></table>';html+=`<div class="trace-list"><div class="trace-item">Thread model: <b>${$('threadModel').value}</b></div><div class="trace-item">Workers share the parent process address space; TCB contains TID and per-thread stack state.</div></div>`;$('threadTrace').innerHTML=html};
}

function setupMemory(){
  $('runMemory').onclick=()=>{const total=Number($('memTotal').value);const req=csv($('memRequests').value);let holes=[{start:0,size:total,free:true}];const allocations=[];req.forEach((size,i)=>{let idx=-1;const candidates=holes.map((h,j)=>({h,j})).filter(x=>x.h.free&&x.h.size>=size);if(candidates.length){if($('fitPolicy').value==='Best-Fit')candidates.sort((a,b)=>a.h.size-b.h.size);if($('fitPolicy').value==='Worst-Fit')candidates.sort((a,b)=>b.h.size-a.h.size);idx=candidates[0].j;const h=holes[idx];allocations.push({pid:`P${i+1}`,start:h.start,size,free:false});h.start+=size;h.size-=size;if(h.size===0)holes.splice(idx,1)}});holes.push(...allocations);holes.sort((a,b)=>a.start-b.start);$('memoryMap').innerHTML=`<div class="memory-block">${holes.map(h=>`<div style="flex:${Math.max(1,h.size)};background:${h.free?'#9aa4ba':'#5668c7'}">${h.free?'Free':'P'+(h.pid?.slice(1)||'?')}<br>${h.size}K</div>`).join('')}</div><table class="input-table"><thead><tr><th>Process</th><th>Start</th><th>Size</th><th>Status</th></tr></thead><tbody>${allocations.map(a=>`<tr><td>${a.pid}</td><td>${a.start-a.size}</td><td>${a.size}</td><td>Allocated</td></tr>`).join('')}</tbody></table>`};
  $('runAddress').onclick=()=>{const base=Number($('baseReg').value),limit=Number($('limitReg').value),logical=Number($('logicalAddress').value);if(logical<0||logical>=limit){$('addressTrace').innerHTML=`<div class="warning-box">TRAP: Address ${logical} is outside limit ${limit}. Context: ${base} + ${logical} blocked.</div>`}else{$('addressTrace').innerHTML=`<div class="success-box">VALID: Physical Address = ${base}+${logical} = ${base+logical}</div>`}};
  $('runHeap').onclick=()=>{const size=Number($('arenaSize').value)||64;const ops=($('heapOps').value||'').split('\n').filter(Boolean);let arena=new Array(size).fill(null),blocks=[],$out='';ops.forEach(op=>{const p=op.split(',').map(v=>v.trim());if(p[0]==='malloc'||p[0]==='calloc'){const n=p[0]==='calloc'?Number(p[1])*Number(p[2]):Number(p[1]);const start=arena.findIndex((v,i)=>i+n<=size&&arena.slice(i,i+n).every(x=>x===null));if(start>=0){blocks.push({start,size:n,free:false});arena.fill('X',start,start+n);$out+=`<div class="trace-item">${p[0]}(${n}) → address ${start}</div>`}else $out+='<div class="trace-item">Allocation failed: no contiguous block</div>'}if(p[0]==='free'){const b=blocks.find(x=>!x.free&&x.start===Number(p[1]))||blocks[Number(p[1])];if(b){b.free=true;arena.fill(null,b.start,b.start+b.size);$out+=`<div class="trace-item">free() → block at ${b.start} released</div>`}}if(p[0]==='realloc'){const b=blocks.find(x=>!x.free&&x.start===Number(p[1]))||blocks[Number(p[1])];const n=Number(p[2]);if(b){arena.fill(null,b.start,b.start+b.size);b.size=n;if(b.start+n<=size){arena.fill('X',b.start,b.start+n);$out+=`<div class="trace-item">realloc(block ${b.start}, ${n}) → resized</div>`}}}});$('heapTrace').innerHTML=$out+`<div class="memory-block">${blocks.map(b=>`<div style="flex:${b.size};background:${b.free?'#9aa4ba':'#5668c7'}">${b.free?'Free':'Used'}<br>${b.start}-${b.start+b.size-1}</div>`).join('')}</div>`};
}

function setupRag(){
  $('runRag').onclick=()=>{const edges=($('ragEdges').value||'').split(',').map(v=>v.trim()).filter(Boolean);const graph={};edges.forEach(e=>{const [a,b]=e.split('-');graph[a]??=[];graph[a].push(b)});const visited=new Set(),stack=new Set();let cycle=false;function dfs(n){visited.add(n);stack.add(n);for(const x of graph[n]||[]){if(!visited.has(x)&&dfs(x))return true;if(stack.has(x))return true}stack.delete(n);return false}for(const n of Object.keys(graph))if(dfs(n)){cycle=true;break}$('ragTrace').innerHTML=cycle?'<div class="warning-box">Cycle / deadlock detected in wait-for graph.</div>':'<div class="success-box">No cycle detected. System is not deadlocked.</div>'};
  $('runRecovery').onclick=()=>{const values=rows($('recoveryRows').value.replace(/P\d+:?/g,'').replace(/:/g,','));let candidate=0;if(values.length)candidate=values.map((v,i)=>({i,v:v[0]})).sort((a,b)=>a.v-b.v)[0].i;$('recoveryTrace').innerHTML=`<div class="success-box">Selected victim: P${candidate}. Recovery: preempt resources and rollback the process.</div>`};
}

addCourseShell();
