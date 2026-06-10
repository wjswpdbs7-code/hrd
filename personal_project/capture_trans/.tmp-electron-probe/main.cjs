console.log('versions', process.versions.electron);
try{const e=require('electron'); console.log('electron type', typeof e, Array.isArray(e), e && Object.keys(e).slice(0,10), String(e).slice(0,80));}catch(err){console.error('electron err', err)}
try{const em=require('electron/main'); console.log('main type', typeof em, em && Object.keys(em).slice(0,10));}catch(err){console.error('main err', err.message)}
setTimeout(()=>process.exit(0), 100);
