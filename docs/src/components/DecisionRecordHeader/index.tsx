import {useDoc} from '@docusaurus/plugin-content-docs/client';

const fields = [
  ['status', 'Status'],
  ['date', 'Date'],
  ['decision-makers', 'Decision-makers'],
  ['consulted', 'Consulted'],
  ['informed', 'Informed'],
] as const;

function formatValue(value: unknown): string | undefined {
  if (typeof value === 'string') {
    return value.trim() || undefined;
  }
  if (value instanceof Date && Number.isFinite(value.getTime())) {
    return value.toISOString().slice(0, 10);
  }
  if (Array.isArray(value)) {
    const items = value.map(formatValue).filter(Boolean);
    return items.length > 0 ? items.join(', ') : undefined;
  }
  return undefined;
}

export default function DecisionRecordHeader() {
  const {frontMatter} = useDoc();
  const summary = formatValue(frontMatter.summary);
  const metadata = fields
    .map(([key, label]) => ({
      label,
      value: formatValue(frontMatter[key]),
    }))
    .filter(
      (field): field is {label: string; value: string} =>
        field.value !== undefined,
    );

  if (!summary && metadata.length === 0) {
    return null;
  }

  return (
    <aside className="decision-record-header" aria-label="Decision record metadata">
      {summary && <p className="decision-record-header__summary">{summary}</p>}
      {metadata.length > 0 && (
        <dl className="decision-record-header__metadata">
          {metadata.map(({label, value}) => (
            <div key={label}>
              <dt>{label}</dt>
              <dd>{value}</dd>
            </div>
          ))}
        </dl>
      )}
    </aside>
  );
}
