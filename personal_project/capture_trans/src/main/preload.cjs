const { contextBridge, ipcRenderer } = require('electron');

contextBridge.exposeInMainWorld('captureTrans', {
  loadSettings: () => ipcRenderer.invoke('settings:load'),
  saveSettings: (settings) => ipcRenderer.invoke('settings:save', settings),
  selectRegion: () => ipcRenderer.invoke('capture:select-region'),
  recognize: (payload) => ipcRenderer.invoke('ocr:recognize', payload),
  copyImage: (dataUrl) => ipcRenderer.invoke('clipboard:write-image', dataUrl),
  copyText: (text) => ipcRenderer.invoke('clipboard:write-text', text),
  saveImage: (dataUrl) => ipcRenderer.invoke('file:save-image', dataUrl),
  onShortcut: (callback) => ipcRenderer.on('capture:shortcut', callback),
  onSelectorScreenshot: (callback) => ipcRenderer.on('selector:screenshot', (_event, data) => callback(data)),
  selectorDone: (result) => ipcRenderer.send('selector:done', result)
});
