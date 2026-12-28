import Link from '@docusaurus/Link';
import {usePluginData} from '@docusaurus/useGlobalData';

type DecisionRecord = {
  year: string;
  id: string;
  title: string;
  summary: string;
  date: string;
  link: string;
};

type DecisionRecordData = {
  records: DecisionRecord[];
};

export default function DecisionRecordList() {
  const {records} = usePluginData(
    'decision-records',
  ) as DecisionRecordData;
  const years = [...new Set(records.map((record) => record.year))].sort();

  if (records.length === 0) {
    return <p>No architecture decision records have been published yet.</p>;
  }

  return (
    <>
      {years.map((year) => (
        <section key={year}>
          <h2>{year}</h2>
          <table>
            <thead>
              <tr>
                <th scope="col">ID</th>
                <th scope="col">Date</th>
                <th scope="col">Title</th>
                <th scope="col">Short description</th>
              </tr>
            </thead>
            <tbody>
              {records
                .filter((record) => record.year === year)
                .map((record) => (
                  <tr key={record.link}>
                    <td>{record.id}</td>
                    <td>{record.date}</td>
                    <td>
                      <Link to={record.link}>{record.title}</Link>
                    </td>
                    <td>{record.summary}</td>
                  </tr>
                ))}
            </tbody>
          </table>
        </section>
      ))}
    </>
  );
}
