import type {ReactNode} from 'react';
import useDocusaurusContext from '@docusaurus/useDocusaurusContext';
import useBaseUrl from '@docusaurus/useBaseUrl';
import Layout from '@theme/Layout';
import Link from '@docusaurus/Link';

export default function Home(): ReactNode {
  const {siteConfig} = useDocusaurusContext();
  const logoLight = useBaseUrl('/img/logo-light.png');
  const logoDark = useBaseUrl('/img/logo-dark.png');
  const exampleImg = useBaseUrl('/img/homepage-example.png');

  return (
    <Layout>
      <header className="text--center padding-vert--xl">
        <div
          style={{
            display: 'flex',
            alignItems: 'center',
            justifyContent: 'center',
            gap: '1rem',
          }}>
          <img
            className="only-on-light"
            style={{width: '4rem', height: '4rem', objectFit: 'contain'}}
            src={logoLight}
            alt="Nebula logo (light)"
          />
          <img
            className="only-on-dark"
            style={{width: '4rem', height: '4rem', objectFit: 'contain'}}
            src={logoDark}
            alt="Nebula logo (dark)"
          />
          <h1 className="hero__title" style={{fontSize: '4rem', margin: 0}}>
            {siteConfig.title}
          </h1>
        </div>
        <p className="hero__subtitle">{siteConfig.tagline}</p>
        <img
          style={{margin: 'auto', padding: '1rem'}}
          src={exampleImg}
          alt="Nebula "
        />
        <p><b>Get started:</b> <Link href='/docs/how-to-guides/installation'>install it</Link> on Windows, macOS or Linux, then follow the <Link href='/docs/how-to-guides/first-program'>first program guide</Link>.</p>
      </header>

      <main className="container padding-vert--lg text--center">

        {/* Documentation organisation */}
        <section id="how-this-documentation-is-organised">
          <h1>How this documentation is organised</h1>

          <p>
            The documentation follows the{' '}
            <Link href="https://diataxis.fr/">Diátaxis</Link>{' '}
            framework, so each section answers a different kind of question.
          </p>

          <div className="table-responsive">
            <table style={{width: '100%', margin: '0 auto', textAlign: 'center'}}>
              <thead>
                <tr>
                  <th>Section</th>
                  <th>Answers</th>
                  <th>Start here if you...</th>
                </tr>
              </thead>
              <tbody>
                <tr>
                  <td><Link to="/docs/tutorials/">Tutorials</Link></td>
                  <td>How do I get started?</td>
                  <td>Are new to Nebula and want to learn through practical examples.</td>
                </tr>
                <tr>
                  <td><Link to="/docs/how-to-guides/">How-to guides</Link></td>
                  <td>How do I achieve X?</td>
                  <td>Need to accomplish a specific task or solve a particular problem.</td>
                </tr>
                <tr>
                  <td><Link to="/docs/references/">References</Link></td>
                  <td>What exactly does this do?</td>
                  <td>Need detailed technical information about Nebula's features and APIs.</td>
                </tr>
                <tr>
                  <td><Link to="/docs/explanations/">Explanations</Link></td>
                  <td>Why is it like this?</td>
                  <td>Want to understand the architecture, design and underlying concepts.</td>
                </tr>
                <tr>
                  <td><Link to="/docs/decisions/">Decisions</Link></td>
                  <td>Why was this chosen?</td>
                  <td>Want to understand the reasoning behind architectural and technical decisions.</td>
                </tr>
                <tr>
                  <td><Link to="/docs/development/">Development</Link></td>
                  <td>How do I contribute?</td>
                  <td>Want to build, test, extend or contribute to Nebula.</td>
                </tr>
              </tbody>
            </table>
          </div>
        </section>
      </main>
    </Layout>
  );
}
