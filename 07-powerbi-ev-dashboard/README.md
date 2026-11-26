# Power BI Dashboard: EV Market Expansion

**Grade: Distinction** · Unit 19: Business Intelligence · 2025

## The problem

SmartDrive Technologies (fictional), an electric vehicle maker, needed to decide which countries to expand into. As its junior data analyst, I built a BI dashboard to compare markets.

## What I did

1. **Gathered data** from the World Bank and Our World in Data: CO₂ emissions, GDP per capita, minimum wage, gasoline prices, electricity consumption and unemployment by country.
2. **Cleaned and shaped the data (ETL)** in Power Query, ready to model.
3. **Built a first version and tested it** against 10 test cases, covering slicers, KPIs, layout, colour, map filtering, labels, tooltips and usability. Most failed, which gave me a clear list of fixes.
4. **Redesigned it from peer and tutor feedback** (7 responses). I added KPI cards at the top, a consistent theme, a working country slicer and map, and removed duplicate visuals.

| Before | After |
|---|---|
| ![First version](images/dashboard-before.png) | ![Final version](images/dashboard-after.png) |

## Result

Based on the indicators shown, I shortlisted the **Netherlands** for further market research, followed by Germany, the United States and the United Kingdom. I considered affordability, electricity consumption, fuel prices and environmental indicators.

## Interpretation and limitations

This is an exploratory country-screening exercise, not a forecast of EV demand or a definitive investment recommendation. The indicators are broad country-level proxies; the analysis does not include EV sales/adoption, charging-network coverage, incentives, or market-share data. The dashboard's charts should show the unit and data year for each measure so comparisons can be interpreted correctly.

The public project includes before-and-after screenshots and the analysis write-up. The Power BI `.pbix` file and input dataset are not included, so the model and data preparation cannot currently be reproduced from this repository.

## Skills shown

Power BI · Power Query (ETL) · data modelling · dashboard design · test planning · data-driven recommendations
