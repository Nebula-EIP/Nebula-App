const fs = require('node:fs/promises');
const path = require('node:path');
const {parseMarkdownFile} = require('@docusaurus/utils');

function getDocsRouteBasePath(siteConfig) {
  const classicPreset = (siteConfig.presets ?? []).find((preset) =>
    Array.isArray(preset) ? preset[0] === 'classic' : preset === 'classic',
  );
  const options = Array.isArray(classicPreset) ? classicPreset[1] : {};
  const routeBasePath = (options?.docs?.routeBasePath ?? 'docs').replace(
    /^\/+|\/+$/g,
    '',
  );

  return routeBasePath ? `/${routeBasePath}` : '';
}

module.exports = function decisionRecordsPlugin(context) {
  const decisionsDir = path.join(context.siteDir, 'docs', 'decisions');
  const docsRouteBasePath = getDocsRouteBasePath(context.siteConfig);

  return {
    name: 'decision-records',

    async loadContent() {
      const records = [];
      const yearDirectories = (await fs.readdir(decisionsDir, {withFileTypes: true}))
        .filter((entry) => entry.isDirectory() && /^\d{4}$/.test(entry.name))
        .sort((a, b) => a.name.localeCompare(b.name));

      for (const yearDirectory of yearDirectories) {
        const year = yearDirectory.name;
        const yearPath = path.join(decisionsDir, year);
        const files = (await fs.readdir(yearPath, {withFileTypes: true}))
          .filter(
            (entry) =>
              entry.isFile() && /\.(md|mdx)$/.test(path.extname(entry.name)),
          )
          .sort((a, b) => a.name.localeCompare(b.name));

        for (const file of files) {
          const filePath = path.join(yearPath, file.name);
          const fileContent = await fs.readFile(filePath, 'utf8');
          const {frontMatter} = await parseMarkdownFile({
            filePath,
            fileContent,
            parseFrontMatter: context.siteConfig.markdown.parseFrontMatter,
          });
          const requiredString = (field) => {
            const value = frontMatter[field];
            if (typeof value !== 'string' || value.trim() === '') {
              throw new Error(
                `Decision record "${filePath}" must define a non-empty "${field}" field.`,
              );
            }
            return value.trim();
          };

          const title = requiredString('title');
          const summary = requiredString('summary');
          const dateValue = frontMatter.date;
          const date =
            dateValue instanceof Date ? dateValue : new Date(String(dateValue));
          if (!Number.isFinite(date.getTime())) {
            throw new Error(
              `Decision record "${filePath}" must define a valid "date" field.`,
            );
          }

          const fileName = path.basename(file.name, path.extname(file.name));
          const numberedFile = /^(\d+)-(.+)$/.exec(fileName);
          const id = numberedFile?.[1] ?? '';
          const defaultSlug = numberedFile?.[2] ?? fileName;
          const slug =
            typeof frontMatter.slug === 'string'
              ? frontMatter.slug.replace(/^\/+/, '')
              : `decisions/${year}/${defaultSlug}`;

          records.push({
            year,
            id,
            title,
            summary,
            date: date.toISOString().slice(0, 10),
            link: `${docsRouteBasePath}/${slug}`,
          });
        }
      }

      return {records};
    },

    contentLoaded({content, actions}) {
      actions.setGlobalData(content);
    },

    getPathsToWatch() {
      return [decisionsDir];
    },
  };
};
