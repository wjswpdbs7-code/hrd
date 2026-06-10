try{const e=require('electron/main'); console.log('main ok', typeof e.app, !!e.BrowserWindow);}catch(err){console.error('main err', err.message)}
try{const e=require('electron'); console.log('electron ok', typeof e.app, !!e.BrowserWindow, String(e).slice(0,40));}catch(err){console.error('electron err', err.message)}
setTimeout(()=>process.exit(0),100);
