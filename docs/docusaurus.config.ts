import {themes as prismThemes} from 'prism-react-renderer';
import type {Config} from '@docusaurus/types';
import type * as Preset from '@docusaurus/preset-classic';

const baseUrl = process.env.BASE_URL ?? '/Nebula-App/';
const apiReferencePath = `pathname://${baseUrl}api/index.html`;

const config: Config = {
  title: 'Nebula Docs',
  tagline: 'The visual, high-performance, community-driven C++ editor.',
  favicon: 'img/favicon.ico',

  future: {
    v4: true,
  },

  url: 'https://nebula-eip.github.io',
  baseUrl,

  organizationName: 'Nebula-EIP',
  projectName: 'Nebula-App',

  onBrokenLinks: 'throw',

  markdown: {
    mermaid: true,
  },

  themes: ['@docusaurus/theme-mermaid'],

  plugins: ['./plugins/decision-records'],

  clientModules: ['./src/client-modules/d3-transition.ts'],

  i18n: {
    defaultLocale: 'en',
    locales: ['en'],
  },

  presets: [
    [
      'classic',
      {
        docs: {
          routeBasePath: '/docs/',
          sidebarPath: './sidebars.ts',
        },
        blog: false,
        theme: {
          customCss: './src/css/custom.css',
        },
      } satisfies Preset.Options,
    ],
  ],

  themeConfig: {
    image: 'img/nebula-social-card.jpg',
    colorMode: {
      respectPrefersColorScheme: true,
    },
    navbar: {
      logo: {
        alt: 'Nebula Logo',
        src: 'img/nebula-light.png',
        srcDark: 'img/nebula-dark.png',
      },
      items: [
        {
          type: 'docSidebar',
          sidebarId: 'tutorialSidebar',
          position: 'left',
          label: 'Tutorials',
        },
        {
          type: 'docSidebar',
          sidebarId: 'howToSidebar',
          position: 'left',
          label: 'How-to guides',
        },
        {
          type: 'docSidebar',
          sidebarId: 'referenceSidebar',
          position: 'left',
          label: 'References',
        },
        {
          type: 'docSidebar',
          sidebarId: 'explanationSidebar',
          position: 'left',
          label: 'Explanations',
        },
        {
          type: 'docSidebar',
          sidebarId: 'decisionSidebar',
          position: 'left',
          label: 'Decisions',
        },
        {
          type: 'docSidebar',
          sidebarId: 'developmentSidebar',
          position: 'left',
          label: 'Development',
        },
        {
          type: 'docSidebar',
          sidebarId: 'issuesSidebar',
          position: 'left',
          label: 'Issues Archive',
        },
        {
          href: apiReferencePath,
          label: 'API Reference',
          position: 'left',
        },
      ],
    },
    footer: {
      style: 'dark',
      copyright: `Copyright ©2025 Nebula Organisation. Licensed under the MIT License`,
    },
    prism: {
      theme: prismThemes.github,
      darkTheme: prismThemes.dracula,
    },
  } satisfies Preset.ThemeConfig,
};

export default config;
