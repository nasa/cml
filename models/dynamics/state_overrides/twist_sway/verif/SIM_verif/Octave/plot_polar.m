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

function fig = plot_polar(fig, data, profile)
  figure(fig)
  clf
  plot(data(:,2),data(:,3))
  title(strcat('Linear Perturbations In the Normal and Parallel Direction for ',profile,' Profile'))
  xlabel('Parallel Perturbation / m')
  ylabel('Normal Perturbation / m')
  filename = strcat('figure_',num2str(fig),'.png');
  saveas( fig, filename);
  fig++;
endfunction
