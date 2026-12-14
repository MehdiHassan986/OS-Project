const trace = {gantt: [], metrics: {}, pageTables: [], diskMovements: [], ragMatrices: []};
const el = id => document.getElementById(id);

function parseCsvNumbers(text) {
  return text.split(',').map(v => Number(v.trim())).filter(v => Number.isFinite(v));
}

function parseRows(text) {
  return text.trim().split('\n').map(row => row.split(',').map(v => Number(v.trim())));
}

function renderGantt(id, records) {
  const target = el(id);
  if (!target) return;
  target.innerHTML = records.map(r => `<div class="gantt-block" style="flex:${Math.max(1, r.end-r.start)}" title="P${r.pid}: ${r.start}-${r.end}">P${r.pid}<br><small>${r.start}-${r.end}</small></div>`).join('');
}

function readProcesses() {
  const fallback = [{pid:1,arrival:0,burst:8,priority:2},{pid:2,arrival:1,burst:4,priority:1},{pid:3,arrival:2,burst:9,priority:3},{pid:4,arrival:3,burst:5,priority:2}];
  const text = el('cpuProcesses')?.value;
  if (!text) return fallback;
  const rows = parseRows(text).filter(r => r.length >= 3);
  return rows.length ? rows.map(r => ({pid:r[0],arrival:r[1],burst:r[2],priority:r[3] ?? 0})) : fallback;
}

function processCpu() {
  const algorithm = el('cpuAlgorithm').value;
  const quantum = Math.max(1, Number(el('quantum').value) || 2);
  const items = readProcesses().map(p => ({...p, remaining:p.burst, response:null, completion:null, waiting:0, turnaround:0, level:0}));
  let time = 0;
  let records = [];
  const completed = [];

  if (['FCFS','SJF','Priority NP'].includes(algorithm)) {
    while (completed.length < items.length) {
      const ready = items.filter(p => p.arrival <= time && p.remaining > 0 && !completed.includes(p));
      if (!ready.length) { time++; continue; }
      let next;
      if (algorithm === 'SJF') next = ready.sort((a,b) => a.remaining-b.remaining || a.arrival-b.arrival || a.pid-b.pid)[0];
      else if (algorithm === 'Priority NP') next = ready.sort((a,b) => a.priority-b.priority || a.arrival-b.arrival || a.pid-b.pid)[0];
      else next = ready.sort((a,b) => a.arrival-b.arrival || a.pid-b.pid)[0];
      if (next.response === null) next.response = time-next.arrival;
      records.push({pid:next.pid,start:time,end:time+next.remaining,response:next.response});
      time += next.remaining;
      next.remaining = 0;
      next.completion = time;
      next.turnaround = time-next.arrival;
      next.waiting = next.turnaround-next.burst;
      completed.push(next);
    }
  } else if (['SRTF','Priority P'].includes(algorithm)) {
    while (completed.length < items.length) {
      const ready = items.filter(p => p.arrival <= time && p.remaining > 0);
      if (!ready.length) { time++; continue; }
      const next = algorithm === 'SRTF'
        ? ready.sort((a,b) => a.remaining-b.remaining || a.arrival-b.arrival || a.pid-b.pid)[0]
        : ready.sort((a,b) => a.priority-b.priority || a.remaining-b.remaining || a.arrival-b.arrival)[0];
      if (next.response === null) next.response = time-next.arrival;
      if (records.length && records.at(-1).pid === next.pid && records.at(-1).end === time) records.at(-1).end++;
      else records.push({pid:next.pid,start:time,end:time+1,response:next.response});
      next.remaining--;
      time++;
      if (next.remaining === 0) {
        next.completion = time;
        next.turnaround = time-next.arrival;
        next.waiting = next.turnaround-next.burst;
        completed.push(next);
      }
    }
  } else {
    const ready = [];
    while (completed.length < items.length || ready.length) {
      items.filter(p => p.arrival <= time && p.remaining > 0 && !completed.includes(p)).forEach(p => {
        if (!ready.includes(p)) ready.push(p);
      });
      if (!ready.length) { time++; continue; }
      const next = ready.shift();
      if (next.response === null) next.response = time-next.arrival;
      const slice = Math.min(algorithm === 'MLFQ' ? quantum * (next.level + 1) : quantum, next.remaining);
      records.push({pid:next.pid,start:time,end:time+slice,response:next.response});
      time += slice;
      next.remaining -= slice;
      if (next.remaining > 0) {
        if (algorithm === 'MLFQ') next.level = Math.min(3, next.level+1);
        ready.push(next);
      } else {
        next.completion = time;
        next.turnaround = time-next.arrival;
        next.waiting = next.turnaround-next.burst;
        completed.push(next);
      }
    }
  }

  renderGantt('cpuGantt', records);
  renderGantt('overviewGantt', records);
  el('overviewCpu').textContent = algorithm;
  el('processTable').innerHTML = items.map(p => `<tr><td>P${p.pid}</td><td>${p.arrival}</td><td>${p.burst}</td><td>${p.priority}</td></tr>`).join('');
  el('cpuResults').innerHTML = items.sort((a,b)=>a.pid-b.pid).map(p => `<tr><td>P${p.pid}</td><td>${p.completion}</td><td>${p.turnaround}</td><td>${p.waiting}</td><td>${p.response}</td></tr>`).join('');
  const avg = key => (items.reduce((sum,p)=>sum+p[key],0)/items.length).toFixed(2);
  el('overviewMetrics').innerHTML = `<div class="metric-row"><span>Average waiting</span><strong>${avg('waiting')}</strong></div><div class="metric-row"><span>Average turnaround</span><strong>${avg('turnaround')}</strong></div><div class="metric-row"><span>Context switches</span><strong>${Math.max(0,records.length-1)}</strong></div>`;
  trace.gantt = records.map(r => ({start:r.start,end:r.end,owner:`P${r.pid}`,state:'RUNNING'}));
}

function processPaging() {
  const frames = Math.max(1, Number(el('frameCount').value) || 3);
  const refs = parseCsvNumbers(el('references').value);
  const algorithm = el('pagingAlgorithm').value;
  const memory = [];
  const lastUsed = new Array(frames).fill(-1);
  const frequency = new Map();
  const usedBits = new Array(frames).fill(0);
  const dirtyBits = new Array(frames).fill(0);
  let clockIndex = 0;
  let faults = 0;
  let fifoQueue = [];
  const snapshots = [];

  refs.forEach((page,i) => {
    const hit = memory.includes(page);
    let victim = null;

    if (hit) {
      const index = memory.indexOf(page);
      lastUsed[index] = i;
      usedBits[index] = 1;
      frequency.set(page,(frequency.get(page)||0)+1);
    } else {
      faults++;
      frequency.set(page,1);

      if (memory.length < frames) {
        memory.push(page);
        const index = memory.length-1;
        lastUsed[index] = i;
        usedBits[index] = 1;
        fifoQueue.push(index);
      } else {
        if (algorithm === 'FIFO') {
          victim = fifoQueue.shift();
          fifoQueue.push(victim);
        } else if (algorithm === 'LRU') {
          victim = 0;
          for (let j=1;j<frames;j++) if (lastUsed[j]<lastUsed[victim]) victim=j;
        } else if (algorithm === 'MRU') {
          victim = 0;
          for (let j=1;j<frames;j++) if (lastUsed[j]>lastUsed[victim]) victim=j;
        } else if (algorithm === 'OPT') {
          victim = 0;
          let farthest = -1;
          memory.forEach((p,j)=>{
            let next = -1;
            for (let k=i+1;k<refs.length;k++) if (refs[k]===p) { next=k; break; }
            if (next===-1) next=Number.MAX_SAFE_INTEGER;
            if (next>farthest) { farthest=next; victim=j; }
          });
        } else if (algorithm === 'LFU') {
          victim = 0;
          for (let j=1;j<frames;j++) if ((frequency.get(memory[j])||0)<(frequency.get(memory[victim])||0)) victim=j;
        } else if (algorithm === 'MFU') {
          victim = 0;
          for (let j=1;j<frames;j++) if ((frequency.get(memory[j])||0)>(frequency.get(memory[victim])||0)) victim=j;
        } else if (algorithm === 'Random') {
          victim = Math.floor((i*7+3)%frames);
        } else if (algorithm === 'Enhanced CLOCK') {
          let found = false;
          for (let pass=0;pass<2&&!found;pass++) {
            for (let j=0;j<frames&&!found;j++) {
              const index=(clockIndex+j)%frames;
              if (usedBits[index]===0&&dirtyBits[index]===0) { victim=index; found=true; }
            }
            if (!found) {
              for (let j=0;j<frames;j++) dirtyBits[(clockIndex+j)%frames] &= usedBits[(clockIndex+j)%frames];
              for (let j=0;j<frames&&!found;j++) {
                const index=(clockIndex+j)%frames;
                if (usedBits[index]===0) { victim=index; found=true; }
              }
            }
          }
          if (victim===null) victim=clockIndex;
          clockIndex=(victim+1)%frames;
        } else {
          while (usedBits[clockIndex]===1) {
            usedBits[clockIndex]=0;
            clockIndex=(clockIndex+1)%frames;
          }
          victim=clockIndex;
          clockIndex=(clockIndex+1)%frames;
        }

        const replaced=memory[victim];
        memory[victim]=page;
        lastUsed[victim]=i;
        usedBits[victim]=1;
        dirtyBits[victim]=0;
        if (algorithm==='FIFO') fifoQueue=fifoQueue.map(x=>x===victim?victim:x);
        snapshots.push({page,frames:[...memory],fault:true,victim:replaced});
        return;
      }
    }
    snapshots.push({page,frames:[...memory],fault:!hit,victim:null});
  });

  el('pageFaultResult').textContent = `${algorithm}: ${faults} faults, ${refs.length-faults} hits, ${(refs.length ? (refs.length-faults)/refs.length*100 : 0).toFixed(1)}% hit ratio`;
  el('overviewFaults').textContent = faults;
  el('pageTimeline').innerHTML = snapshots.map((s,i)=>`<div class="page-row ${s.fault?'fault':'hit'}"><small>${i+1}: ${s.page}</small><strong>${s.frames.join(' ')||'empty'}</strong><small>${s.fault?'FAULT':'HIT'}</small></div>`).join('');
  el('pageTraceTable').innerHTML=snapshots.map((s,i)=>`<tr><td>${i+1}</td><td>${s.page}</td><td>${s.fault?'FAULT':'HIT'}</td><td>[${s.frames.join(', ')}]</td><td>${s.victim===null?'—':s.victim}</td></tr>`).join('');
  trace.pageTables=snapshots.map((s,i)=>({tick:i,pid:1,frameNumbers:s.frames,validBits:s.frames.map(()=>true)}));
}

function processDisk() {
  const head = Number(el('diskHead').value) || 0;
  const cylinderCount = Number(el('diskCylinderCount')?.value) || 200;
  const requests = parseCsvNumbers(el('diskRequests').value);
  const algorithm = el('diskAlgorithm').value;
  const direction = el('diskDirection')?.value || 'UP';
  let sequence = [...requests];

  if (algorithm === 'SSTF') {
    let current = head;
    const pending = [...requests];
    sequence = [];
    while (pending.length) {
      pending.sort((a,b)=>Math.abs(a-current)-Math.abs(b-current)||a-b);
      const next = pending.shift();
      sequence.push(next);
      current = next;
    }
  } else if (algorithm === 'SCAN' || algorithm === 'LOOK') {
    const lowerAsc=requests.filter(x=>x<head).sort((a,b)=>a-b);
    const lowerDesc=[...lowerAsc].reverse();
    const upperAsc=requests.filter(x=>x>=head).sort((a,b)=>a-b);
    const upperDesc=[...upperAsc].reverse();
    sequence=algorithm==='SCAN'
      ? (direction==='UP' ? [...upperAsc,cylinderCount-1,...lowerDesc] : [...lowerDesc,0,...upperAsc])
      : (direction==='UP' ? [...upperAsc,...lowerDesc] : [...lowerDesc,...upperAsc]);
  } else if (algorithm === 'C-SCAN' || algorithm === 'C-LOOK') {
    const lowerAsc=requests.filter(x=>x<head).sort((a,b)=>a-b);
    const lowerDesc=[...lowerAsc].reverse();
    const upperAsc=requests.filter(x=>x>=head).sort((a,b)=>a-b);
    const upperDesc=[...upperAsc].reverse();
    sequence=algorithm==='C-SCAN'
      ? (direction==='UP' ? [...upperAsc,cylinderCount-1,0,...lowerAsc] : [...lowerDesc,0,cylinderCount-1,...upperDesc])
      : (direction==='UP' ? [...upperAsc,...lowerAsc] : [...lowerDesc,...upperDesc]);
  }

  let current = head;
  let movement = 0;
  const steps=[];
  sequence.forEach(cylinder=>{
    const distance=Math.abs(cylinder-current);
    movement+=distance;
    steps.push({from:current,to:cylinder,distance});
    current=cylinder;
  });

  el('diskSequence').innerHTML=[head,...sequence].map((x,i)=>`<div class="disk-node" title="${i===0?'Start head':'Seek'}">${x}</div>`).join('');
  el('diskMovement').textContent=`${sequence.length} seeks • ${movement} cylinders moved • ${direction} direction`;
  el('overviewDisk').textContent=movement;
  el('diskTraceTable').innerHTML=steps.map((s,i)=>`<tr><td>${i+1}</td><td>${s.from}</td><td>${s.to}</td><td>${s.distance}</td></tr>`).join('');
  trace.diskMovements=steps.map((s,i)=>({tick:i,fromCylinder:s.from,toCylinder:s.to,distance:s.distance}));
}

function bankerSafe(available, allocation, max, request, process) {
  const need = max.map((row,i)=>row.map((value,j)=>value-allocation[i][j]));
  if (request.length !== available.length) return null;
  if (request.some((value,j)=>value>need[process][j] || value>available[j])) return null;
  const work = [...available];
  const alloc = allocation.map(row=>[...row]);
  for (let j=0;j<work.length;j++) { work[j]-=request[j]; alloc[process][j]+=request[j]; }
  const finish = alloc.map(()=>false);
  const safe = [];
  while (safe.length<alloc.length) {
    let found = false;
    for (let i=0;i<alloc.length;i++) {
      if (finish[i]) continue;
      const possible = max[i].every((value,j)=>value-alloc[i][j]<=work[j]);
      if (possible) {
        for (let j=0;j<work.length;j++) work[j]+=alloc[i][j];
        finish[i]=true;
        safe.push(i);
        found=true;
      }
    }
    if (!found) return null;
  }
  return safe;
}

function processBanker() {
  const available=parseCsvNumbers(el('bankAvailable').value);
  const allocation=parseRows(el('bankAllocation').value);
  const max=parseRows(el('bankMax').value);
  const request=parseCsvNumbers(el('bankRequest').value);
  const process=Number(el('bankProcess').value);
  const safe=bankerSafe(available,allocation,max,request,process);
  el('bankResult').textContent=safe ? `SAFE: Request granted. Safe sequence: ${safe.map(p=>`P${p}`).join(' → ')}` : 'UNSAFE: Request denied.';
  trace.ragMatrices=[{available,allocation,max,request,process,decision:safe?'SAFE':'UNSAFE',safeSequence:safe || []}];
}

function setupNavigation() {
  document.querySelectorAll('.nav-btn').forEach(button=>button.addEventListener('click',()=>{
    document.querySelectorAll('.nav-btn').forEach(b=>b.classList.remove('active'));
    document.querySelectorAll('.view').forEach(v=>v.classList.remove('active'));
    button.classList.add('active');
    el(button.dataset.view).classList.add('active');
    el('pageTitle').textContent=button.textContent;
  }));
}

setupNavigation();
el('runCpu').addEventListener('click',processCpu);
el('runPaging').addEventListener('click',processPaging);
el('runDisk').addEventListener('click',processDisk);
el('runBanker').addEventListener('click',processBanker);
el('resetBtn').addEventListener('click',()=>location.reload());
el('exportBtn').addEventListener('click',()=>{
  const blob=new Blob([JSON.stringify(trace,null,2)],{type:'application/json'});
  const link=document.createElement('a');
  link.href=URL.createObjectURL(blob);
  link.download='trace.json';
  link.click();
});

let bufferLevel=2;
function renderBuffer(){el('bufferBars').innerHTML=Array.from({length:5},(_,i)=>`<div style="height:${i<bufferLevel?(i+1)*24:8}px"></div>`).join('')}
renderBuffer();
el('syncBuffer').addEventListener('click',()=>{bufferLevel=bufferLevel>=5?1:bufferLevel+1;renderBuffer()});
el('syncRw').addEventListener('click',()=>{const active=el('rwDisplay').textContent.includes('writer');el('rwDisplay').textContent=active?'2 readers active • 0 writers':'1 writer active • readers blocked'});
for(let i=0;i<5;i++)el('philosophers').insertAdjacentHTML('beforeend',`<div class="philosopher">P${i}</div>`);
el('syncDining').addEventListener('click',()=>{document.querySelectorAll('.philosopher').forEach((p,i)=>p.classList.toggle('active',i%2===0))});

processCpu();
processPaging();
