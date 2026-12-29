import { Layout as FullereneLayout } from '@c60/rspress/theme';

import type { ComponentProps, ReactElement } from 'react';

import './index.css';

// rslint-disable-next-line import/no-relative-parent-imports -- theme/ sits outside src/.
export * from '@c60/rspress/theme';

/** Demo track played with this instrument, shown below the hero on the home page. */
const SpotifyDemo = (): ReactElement => (
  <div
    style={{ boxSizing: 'border-box', margin: '0 auto', maxWidth: '48rem', padding: '2rem 1rem' }}
  >
    <iframe
      title="Spotify: Canon in D ~YM2413 ver.~"
      src="https://open.spotify.com/embed/track/6PXEtGcSJDJDkUITpR5mzV"
      width="100%"
      height="152"
      style={{ border: 0, borderRadius: '12px' }}
      allow="autoplay; clipboard-write; encrypted-media; fullscreen; picture-in-picture"
      loading="lazy"
    />
  </div>
);

export const Layout = (props: ComponentProps<typeof FullereneLayout>): ReactElement => (
  <FullereneLayout {...props} afterHero={<SpotifyDemo />} />
);
