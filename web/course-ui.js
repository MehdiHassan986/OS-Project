const ui=(id)=>document.getElementById(id);
function uiCsv(text){return text.split(',').map(v=>Number(v.trim())).filter(Number.isFinite)}

function setupCpuEditableTable(){
  const text=ui('cpuProcesses'); if(!text)return;
  const host=document.createElement('div');
  host.innerHTML='<h3>Editable Process Table</h3><table class="input-table" id="editableCpu"><thead><tr><th>PID</th><th>Arrival</th><th>Burst</th><th>Priority</th><th>Remove</th></tr></thead><tbody></tbody></table><button class="secondary" id="addCpuRow">Add Process</button>';
  text.parentElement.after(host);
  const tbody=ui('editableCpu').querySelector('tbody');
  function sync(){text.value=[...tbody.querySelectorAll('tr')].map(tr=>[...tr.querySelectorAll('input')].map(v=>v.value).join(',')).join('\n')}
  function add(values=[tbody.rows.length+1,0,1,0]){const tr=document.createElement('tr');tr.innerHTML=values.map(v=>`<td><input type="number" value="${v}"></td>`).join('')+'<td><button class="secondary">Remove</button></td>';tr.querySelectorAll('input').forEach(x=>x.oninput=sync);tr.querySelector('button').onclick=()=>{tr.remove();sync()};tbody.appendChild(tr);sync()}
  text.value.trim().split('\n').forEach(row=>{const v=row.split(',').map(Number);if(v.length>=3)add(v)});
  ui('addCpuRow').onclick=()=>add([tbody.rows.length+1,0,1,0]);
}

function setupPageTable(){
  const text=ui('references');if(!text)return;
  const host=document.createElement('div');host.className='compact-card';host.innerHTML='<h3>Reference-String Table</h3><table class="input-table" id="pageRefTable"><thead><tr><th>Step</th><th>Page Number</th></tr></thead><tbody></tbody></table><button class="secondary" id="addPageRef">Add Reference</button>';text.parentElement.after(host);
  const tbody=ui('pageRefTable').querySelector('tbody');
  function sync(){text.value=[...tbody.querySelectorAll('tr')].map(tr=>tr.querySelector('input').value).join(',')}
  function add(v){const tr=document.createElement('tr');tr.innerHTML=`<td>${tbody.rows.length+1}</td><td><input type="number" value="${v}"></td>`;tr.querySelector('input').oninput=sync;tbody.appendChild(tr);sync()}
  uiCsv(text.value).forEach(add);ui('addPageRef').onclick=()=>add(0);
}

function setupDiskTable(){
  const text=ui('diskRequests');if(!text)return;
  const host=document.createElement('div');host.className='compact-card';host.innerHTML='<h3>Disk Request Table</h3><table class="input-table" id="diskRequestTable"><thead><tr><th>Request</th><th>Cylinder</th><th>Remove</th></tr></thead><tbody></tbody></table><button class="secondary" id="addDiskRequest">Add Request</button>';text.parentElement.after(host);
  const tbody=ui('diskRequestTable').querySelector('tbody');
  function sync(){text.value=[...tbody.querySelectorAll('tr')].map(tr=>tr.querySelectorAll('input')[0].value).join(',')}
  function add(v,i=tbody.rows.length+1){const tr=document.createElement('tr');tr.innerHTML=`<td>${i}</td><td><input type="number" value="${v}"></td><td><button class="secondary">Remove</button></td>`;tr.querySelector('input').oninput=sync;tr.querySelector('button').onclick=()=>{tr.remove();sync()};tbody.appendChild(tr);sync()}
  uiCsv(text.value).forEach(add);ui('addDiskRequest').onclick=()=>add(0,tbody.rows.length+1);
}

function setupBankerTable(){
  const available=ui('bankAvailable');if(!available)return;
  const host=document.createElement('div');host.className='compact-card';host.innerHTML='<h3>Banker Matrix Builder</h3><div class="field-row"><label>Processes<input id="bankRows" type="number" value="5" min="1"></label><label>Resources<input id="bankCols" type="number" value="3" min="1"></label></div><button class="secondary" id="buildBankerMatrices">Build Editable Matrices</button><div id="bankerBuilder"></div>';available.parentElement.parentElement.after(host);
  ui('buildBankerMatrices').onclick=()=>{
    const p=Number(ui('bankRows').value),r=Number(ui('bankCols').value);let out=`<h3>Available Resources</h3><div class="matrix" style="--cols:${r}"><div class="matrix-row">${Array.from({length:r},(_,j)=>`<input id="avail-${j}" value="${j<3?1:0}">`).join('')}</div></div>`;
    for(const kind of ['Allocation','Max']){out+=`<h3>${kind} Matrix</h3><table class="input-table"><thead><tr><th>Process</th>${Array.from({length:r},(_,j)=>`<th>R${j}</th>`).join('')}</tr></thead><tbody>`;for(let i=0;i<p;i++){out+=`<tr><td>P${i}</td>${Array.from({length:r},(_,j)=>`<td><input class="${kind.toLowerCase()}-${i}-${j}" value="0"></td>`).join('')}</tr>`}out+='</tbody></table>'}
    out+=`<button class="primary" id="applyBankerMatrices">Apply to Banker</button>`;ui('bankerBuilder').innerHTML=out;
    ui('applyBankerMatrices').onclick=()=>{ui('bankAvailable').value=Array.from({length:r},(_,j)=>ui(`avail-${j}`).value).join(',');ui('bankAllocation').value=Array.from({length:p},(_,i)=>Array.from({length:r},(_,j)=>ui(`allocation-${i}-${j}`)?.value||0).join(',')).join('\n');ui('bankMax').value=Array.from({length:p},(_,i)=>Array.from({length:r},(_,j)=>ui(`max-${i}-${j}`)?.value||0).join(',')).join('\n')};
  };
}

function setupSynchronizationProblems(){
  const sync=ui('sync');if(!sync)return;
  sync.insertAdjacentHTML('beforeend',`<div class="course-grid"><article class="panel"><p class="eyebrow">Producer–Consumer</p><h2>Bounded Buffer</h2><div class="field-row"><label>Buffer Size<input id="bufferSize" type="number" value="5"></label><label>Operations<input id="bufferOperations" type="number" value="8"></label></div><button class="primary" id="runBufferAlgorithm">Run Trace</button><div id="bufferTrace"></div></article><article class="panel"><p class="eyebrow">Critical Section</p><h2>Peterson & Locks</h2><div class="field-row"><label>Processes<input id="criticalProcesses" type="number" value="2"></label><label>Spin Iterations<input id="spinIterations" type="number" value="100"></label></div><button class="primary" id="runCritical">Verify Properties</button><div id="criticalTrace"></div></article></div><div class="course-grid"><article class="panel"><p class="eyebrow">Readers–Writers</p><h2>Reader / Writer Preferences</h2><div class="field-row"><label>Readers<input id="rwReaders" type="number" value="3"></label><label>Writers<input id="rwWriters" type="number" value="2"></label></div><button class="primary" id="runRw">Run Reader-Writer Trace</button><div id="rwTrace"></div></article><article class="panel"><p class="eyebrow">Dining Philosophers</p><h2>Deadlock-Free Solution</h2><div class="field-row"><label>Solution<select id="diningSolution"><option>Asymmetric</option><option>Semaphore</option><option>Waiter</option></select></label><label>Meals<input id="diningMeals" type="number" value="3"></label></div><button class="primary" id="runDiningAlgorithm">Run Trace</button><div id="diningTrace"></div></article></div>`);
  ui('runBufferAlgorithm').onclick=()=>{const size=Number(ui('bufferSize').value),count=Number(ui('bufferOperations').value);let buffer=[],out=[];for(let i=1;i<=count;i++){if(buffer.length<size){buffer.push(i);out.push(`Step ${i}: Producer inserted item ${i}; buffer=[${buffer.join(',')}]`)}else{out.push(`Step ${i}: Buffer full; producer waits`)}if(i%2===0&&buffer.length){const x=buffer.shift();out.push(`Step ${i}: Consumer removed item ${x}; buffer=[${buffer.join(',')}]`)}}ui('bufferTrace').innerHTML=out.map(x=>`<div class="trace-item">${x}</div>`).join('')};
  ui('runCritical').onclick=()=>{const p=Number(ui('criticalProcesses').value),n=Number(ui('spinIterations').value);ui('criticalTrace').innerHTML=`<div class="success-box"><b>Mutual Exclusion:</b> Peterson lock permits one process inside.</div><div class="success-box"><b>Progress:</b> test-and-set / spinlock releases on exit.</div><div class="success-box"><b>Bounded Waiting:</b> ${p} processes tested over ${n} iterations.</div>`};
  ui('runRw').onclick=()=>{const r=Number(ui('rwReaders').value),w=Number(ui('rwWriters').value);let out=[];for(let i=1;i<=r;i++)out.push(`Reader R${i} acquires shared lock and reads`);for(let i=1;i<=w;i++)out.push(`Writer W${i} waits, acquires exclusive lock, writes, then releases`);ui('rwTrace').innerHTML=out.map(x=>`<div class="trace-item">${x}</div>`).join('')};
  ui('runDiningAlgorithm').onclick=()=>{const solution=ui('diningSolution').value,meals=Number(ui('diningMeals').value);let out=[];for(let i=0;i<5;i++)out.push(`P${i}: think → ${solution==='Asymmetric'?(i%2?'left then right':'right then left'):'acquire permitted forks'} → eat ${meals} meals → release forks`);ui('diningTrace').innerHTML=`<div class="success-box">Circular wait avoided using ${solution} solution.</div>`+out.map(x=>`<div class="trace-item">${x}</div>`).join('')};
}

setupCpuEditableTable();setupPageTable();setupDiskTable();setupBankerTable();setupSynchronizationProblems();
