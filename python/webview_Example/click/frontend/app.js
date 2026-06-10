const countEl = document.getElementById('count');
const increaseButton = document.getElementById('increase');
const decreaseButton = document.getElementById('decrease');

function renderCount(count) {
    countEl.textContent = count;
}

async function requestCounter(path, options = {}) {
    const response = await fetch(path, {
        cache: 'no-store',
        ...options,
    });

    if (!response.ok) {
        throw new Error(`Counter request failed: ${response.status}`);
    }

    const payload = await response.json();
    renderCount(payload.count);
}

requestCounter('/api/counter').catch(() => {
    // Keep the UI usable even if the initial sync fails briefly.
});

increaseButton.addEventListener('click', () => {
    void requestCounter('/api/counter/increase', { method: 'POST' });
});

decreaseButton.addEventListener('click', () => {
    void requestCounter('/api/counter/decrease', { method: 'POST' });
});


