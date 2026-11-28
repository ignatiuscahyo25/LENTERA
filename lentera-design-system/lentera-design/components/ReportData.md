# ReportData

The read-only facts of a report in a sunken well: report ID, phone location, victim count. Values are monospace so coordinates line up and can be read aloud to a rescuer digit by digit.

- Markup: `<div class="lt-data"><dl><div><dt>ID Laporan</dt><dd>LNT-…</dd></div>…</dl></div>`.
- Always show GPS accuracy (±m). If location is unknown, write Lokasi belum ditemukan and keep the SOS button enabled.
- Never truncate an ID or coordinate. They wrap at any character instead.
