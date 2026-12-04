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

function fig = plot_enu_vel(fig, data, profile)
  legend_arr =  {'East','North','Up'};

  hf = figure(fig);
  clf
  for ii = 1:3
    subplot(3,1,ii)
    [hax,h1,h2] = plotyy(data(:,1),data(:,4+ii),data(:,1),data(:,7+ii));
    set (h1, "color", "b");
    set (h2, "color", "r");
    if (ii == 2)
      ylabel(hax(1),'Position Perturbation / m','color','b');
      ylabel(hax(2),'Velocity Perturbation / m s^{-1}','color','r');
    endif

    set(hax,{'ycolor'},{'k';'r'});
    grid
    xlabel('Time / s')
  end
  subplot(3,1,1)
  title(strcat('3-axis ENU PV Perturbations for ',profile,' Profile'))
  subplot(3,1,2)


  filename = strcat('figure_',num2str(fig),'.png');
  saveas( fig, filename);
  fig++;
endfunction

