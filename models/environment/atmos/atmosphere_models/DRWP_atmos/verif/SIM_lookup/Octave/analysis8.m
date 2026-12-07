% Copyright 2026 National Aeronautics and Space Administration
%
% Licensed under the Apache License, Version 2.0 (the "License");
% you may not use this file except in compliance with the License.
% You may obtain a copy of the License at
%
%     http://www.apache.org/licenses/LICENSE-2.0
%
% Unless required by applicable law or agreed to in writing, software
% distributed under the License is distributed on an "AS IS" BASIS,
% WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
% See the License for the specific language governing permissions and
% limitations under the License.

data_sim8=csvread('../RUN_08_mid_run_switch_spec/log_lu_winds.csv',1,0);
data_sim2=csvread('../RUN_02_preload_6_nospec/log_lu_winds.csv',1,0);
data_sim1=csvread('../RUN_01_preload_5_nospec/log_lu_winds.csv',1,0);


filename_base = 'RUN_08_figure_';


fig = 1;
figure(fig)
clf
hold on
plot(data_sim2(1:50,2)/1000,data_sim2(1:50,13),'bo-')
plot(data_sim1(1:50,2)/1000,data_sim1(1:50,13),'ko-')
plot(data_sim8(:,2)/1000,data_sim8(:,13),'ro-')
grid on
title('Variation with Altitude of West-to-East Wind')
xlabel('Altitude / km')
ylabel('Wind velocity / ms^{-1}')
axis([0 100 -30 120])
legend(['RUN\_02';'RUN\_01';'Switching';],'Location','NorthWest')
set(gca, "linewidth", 1, "fontsize", 12)
filename = strcat(filename_base,num2str(fig),'.png');
saveas( fig, filename);
fig++;

figure(fig)
clf
hold on
plot(data_sim2(1:50,2)/1000,data_sim2(1:50,12),'bo-')
plot(data_sim1(1:50,2)/1000,data_sim1(1:50,12),'ko-')
plot(data_sim8(:,2)/1000,data_sim8(:,12),'ro-')
grid on
title('Variation with Altitude of South-to-North Wind')
xlabel('Altitude / km')
ylabel('Wind velocity / ms^{-1}')
axis([0 100 -20 80])
legend(['RUN\_02';'RUN\_01';'Switching';],'Location','NorthWest')
set(gca, "linewidth", 1, "fontsize", 12)
filename = strcat(filename_base,num2str(fig),'.png');
saveas( fig, filename);
fig++;

figure(fig)
clf
hold on
plot(data_sim2(1:50,2)/1000,data_sim2(1:50,14),'bo-')
plot(data_sim1(1:50,2)/1000,data_sim1(1:50,14),'ko-')
plot(data_sim8(:,2)/1000,data_sim8(:,14),'ro-')
grid on
title('Variation with Altitude of Downward Wind')
xlabel('Altitude / km')
ylabel('Wind velocity / ms^{-1}')
axis([0 100 -6 3])
legend(['RUN\_02';'RUN\_01';'Switching';],'Location','SouthWest')
set(gca, "linewidth", 1, "fontsize", 12)
filename = strcat(filename_base,num2str(fig),'.png');
saveas( fig, filename);
