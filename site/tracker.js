const filters = document.querySelector('#filters');
const search = document.querySelector('#search');
const status = document.querySelector('#status');
const groups = [...document.querySelectorAll('#engine-groups .inventory-group')].map(group => ({
  group,
  rows: [...group.querySelectorAll('[data-status]')].map(row => ({
    row,
    text: `${group.querySelector('h3').textContent} ${row.textContent}`.toLowerCase(),
  })),
}));
const resultCount = document.querySelector('#result-count');

function updateResults() {
  const terms = search.value.trim().toLowerCase().split(/\s+/).filter(Boolean);
  let total = 0;
  for (const {group, rows} of groups) {
    let visible = 0;
    for (const {row, text} of rows) {
      const matches = (!status.value || row.dataset.status === status.value)
        && terms.every(term => text.includes(term));
      row.hidden = !matches;
      if (matches) visible += 1;
    }
    group.hidden = visible === 0;
    total += visible;
  }
  resultCount.textContent = total === 0 ? 'No matching components' : `${total} component${total === 1 ? '' : 's'}`;
}

search.addEventListener('input', updateResults);
status.addEventListener('change', updateResults);
filters.hidden = false;
updateResults();
