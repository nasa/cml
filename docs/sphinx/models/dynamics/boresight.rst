#########
Boresight
#########

.. list-table:: Revision History
   :widths: 15 30 30 50
   :header-rows: 1

   * - Version
     - Date
     - Author
     - Purpose
   * - 1
     - July 2025
     - Hirad Mirhashemi
     - Initial version
   * - 2
     - December 2026
     - Zachary Bottorff
     - Introduce clock angle and rates of change

.. contents:: Table of Contents
   :local:
   :class: this-will-duplicate-information-and-it-is-still-useful-here
   :depth: 4

________________________________________________________

Introduction
============

The Boresight model provides a geometric relationship between two reference frames defined by either
known frames or known vehicle point names. It is primarily used to compute the line-of-sight vector
from the source to the target and determine how well-aligned one of the source frame’s axes is with
that direction. It functions more broadly as a spherical-coordinate representation of one reference
frame with respect to another. The model is defined by the following rules:

- **Origin:** The boresight vector originates at the origin of the source frame.

- **Direction:** The vector from the source frame origin to the target frame origin (also known as
  the relative position vector between the two frame origins) defines the boresight direction.

- **Pointing Misalignment:** The model computes the angle between the chosen axis of the source
  frame and the boresight direction vector. This angle quantifies the misalignment between the
  source’s primary pointing axis and the actual direction to the target.

- **Clock Angle:** The model computes a secondary angle that additionally defines a rotation about
  the chosen axis, giving the other angle needed to render the position of the target origin in
  spherical coordinates.

________________________________________________________

Nomenclature and Concepts
=========================

In this documentation, the boresight uses the terms *source-frame* and *target-frame*, which are
defined as follows:

- *Source-frame*: The reference frame located at the origin of the observing system (e.g., sensor or
  spacecraft that is observed) from which the boresight vector originates. This defines the
  orientation and position of the observer.

- *Target-frame*: The reference frame located at the origin of the object or point of interest to be
  observed. This defines the position of the observed point to which the boresight vector will point
  to.

________________________________________________________

Requirements
============

- **CML-BORESIGHT-1**: The model shall accept as input the source reference frame and target reference frame.
- **CML-BORESIGHT-2**: The model shall output the boresight misalignment angle as a scalar quantity.
- **CML-BORESIGHT-3**: The model shall output the clock angle as a scalar quantity.
- **CML-BORESIGHT-4**: The model shall output the range rate between reference frames as a scalar quantity.
- **CML-BORESIGHT-5**: The model shall output the boresight misalignment angle rate as a scalar quantity.
- **CML-BORESIGHT-6**: The model shall output the clock angle rate as a scalar quantity.

________________________________________________________

Model Specification
===================

Model Overview
--------------

The **Boresight** model computes the relative position of a *target-frame* with respect to a
*source-frame*, and calculates the angle between the chosen of the *source-frame* and the vector
pointing to the *target-frame* from the *source-frame*. This model does not construct a new
``jeod::RefFrame``; it simply provides geometric information about the relationship between two existing
frames. The class inherits from :cpp:class:`cml::SubscriptionBase`, allowing the model to participate in the
simulation’s activation and update lifecycle. When active, it subscribes to both the source and
target frames so that their state will be computed by the ``jeod::DynManager``.

The current implementation of this model uses ``std::atan2`` and vector dot products to determine
angles and rates of change. Therefore, it is sensitive to whether zeroes are positive or negative.
If inputs include negative zeroes, the outputs may be expressed in a physically equivalent but
numerically different manner than if those zeroes had been positive. This is because it is not
assumed that a floating point zero means precisely zero, but rather a value too small to be
expressed in the number of bits available.

Code Structure
--------------

.. doxygenclass:: cml::Boresight
   :members:
   :protected-members:
   :private-members:
   :undoc-members:

Note: :cpp:member:`~cml::Boresight::axis_indices` is a 3-element array of :cpp:enum:`cml::Boresight::AxisIndex` enumerations.
This parameter allows for the user to define which angles the boresight
model produces. The first element of :cpp:member:`~cml::Boresight::axis_indices` specifies the axis from which
:cpp:member:`~cml::Boresight::sight_angle` is measured. Then, :cpp:member:`~cml::Boresight::clock_angle` is measured from the second
axis listed in :cpp:member:`~cml::Boresight::axis_indices`
toward the final axis, confined to the plane containing the last two axes. Each axis can also be
flipped to its negative counterpart.

Internally, the model computes the pointing misalignment angle from the x-axis and computes the
clock angle in the yz-plane, starting from +y and increasing toward +z. To allow the user to specify
arbitrary axes, the model first transforms the relative state coordinates such that the chosen
boresight axis becomes the x-axis and the second and third axes become the y-axis and z-axis,
respectively.

Note: The :cpp:member:`~cml::Boresight::source` and :cpp:member:`~cml::Boresight::target` members are stored as pointers rather than references because
the corresponding frames may not exist at construction time. These pointes are declared ``const`` to
prevent unintended modification of the frames. However, their const-ness must be temporarily removed
when performing subscriptions to ensure the frames are active for the ``jeod::DynManager``.

________________________________________________________

Mathematical Formulation
------------------------

Mathematical Nomenclature
~~~~~~~~~~~~~~~~~~~~~~~~~

In this formulation, the following notation is used:

- Vectors and matrices are denoted in bold (e.g. :math:`\mathbf{R}` is a vector).

- Subscripts are used to provide additional descriptions (e.g. :math:`\mathbf{R_{rel}}` describes a
  relative position vector).

- Superscripts are used to provide the reference frame in which the vector is expressed (e.g.
  :math:`\mathbf{R_{rel}^B}` describes a relative position vector expressed in the B-frame).

- Vectors provided in their vector form use subscripts to provide the reference frame in which they
  are expressed (e.g. :math:`\begin{bmatrix} x \\ y \\ z \end{bmatrix}_B`).

Following this notation, the context for each expression is provided below (see
:numref:`Figure {number} <fig-reference-frames>` for an illustration):

- :math:`\mathbf{R_{rel}^{source}}` represents the position vector of the *target-frame* relative to
  the *source-frame*, expressed in the source frame.

- :math:`\mathbf{R_{target}^I}` represents the position of the origin of the target frame, expressed
  in the inertial frame.

- :math:`\mathbf{R_{source}^I}` represents the position of the origin of the source frame, expressed
  in the inertial frame.

- :math:`\mathbf{T_{source/I}}` represents the transformation matrix from the inertial frame to the
  source frame.

- :math:`\theta` represents the sight angle – the angle between the x-axis of the source frame and
  the position vector of the *target-frame* relative to the *source-frame*. Note that user-defined
  axes are transformed such that the boresight axis becomes the x-axis prior to this computation.

- :math:`\phi` represents the clock angle – the angle between the y-axis of the source and the
  projection of the position vector of the *target-frame* relative to the *source-frame* onto the
  yz-plane. Note that user-defined axes are transformed such that the second and third axes become
  the y-axis and z-axis, respectively, prior to this computation.

.. _fig-reference-frames:

.. plot::
    :caption: Geometric illustration of reference frames and vectors.
    :align: center

    import numpy as np
    import matplotlib.pyplot as plt
    from matplotlib.patches import Arc

    fig, ax = plt.subplots(figsize=(10, 7))
    ax.set_aspect("equal")
    ax.axis("off")

    # ------------------------------------------------------------------
    # Colors
    # ------------------------------------------------------------------
    c_inertial = "#2e8b22"   # green
    c_source   = "#f1668a"   # pink/red
    c_target   = "#b7a019"   # dark yellow
    c_vec      = "#b0197a"   # magenta (position vectors)
    c_aux      = "#3b6fd6"   # blue (projection / angle aids)

    # ------------------------------------------------------------------
    # Helper: draw a little 3-axis "frame" (x, y, z) as a pseudo-3D triad
    # ------------------------------------------------------------------
    def draw_frame(origin, color, label, label_offset,
                   x_dir=(1.0, 0.0), y_dir=(0.0, 1.0), z_dir=(-0.55, -0.55),
                   length=1.0):
        ox, oy = origin
        dirs = {"x": x_dir, "y": y_dir, "z": z_dir}
        for name, (dx, dy) in dirs.items():
            ex, ey = ox + dx * length, oy + dy * length
            ax.annotate("", xy=(ex, ey), xytext=(ox, oy),
                        arrowprops=dict(arrowstyle="-|>", color=color, lw=2))
            ax.text(ex + 0.08 * dx, ey + 0.12 * dy,
                    rf"$\hat{{{name}}}$", color=color,
                    fontsize=13, ha="center", va="center")
        lx, ly = label_offset
        ax.text(ox + lx, oy + ly, label, color=color,
                fontsize=13, ha="center", va="center")

    # ------------------------------------------------------------------
    # Frame origins
    # ------------------------------------------------------------------
    inertial = np.array([2.0, 0.5])
    source   = np.array([3.5, 4.2])
    target   = np.array([9.3, 6.3])

    draw_frame(inertial, c_inertial, "Inertial Frame", (-1.4, 0.9))
    draw_frame(source,   c_source,   "Source Frame",   (-1.5, 0.3))
    draw_frame(target,   c_target,   "Target Frame",   (-0.3, 1.3),
               x_dir=(0.6, -0.8), y_dir=(0.2, 1.0), z_dir=(-0.9, -0.1))

    # ------------------------------------------------------------------
    # Position vectors (magenta)
    # ------------------------------------------------------------------
    def draw_vector(p0, p1, label, label_pos, color=c_vec):
        ax.annotate("", xy=p1, xytext=p0,
                    arrowprops=dict(arrowstyle="-|>", color=color, lw=1.3))
        ax.text(*label_pos, label, color=color, fontsize=14,
                ha="center", va="center")

    draw_vector(inertial, source,
                r"$\mathbf{R}^{\mathbf{I}}_{\mathbf{source}}$", (2.2, 2.4))
    draw_vector(inertial, target,
                r"$\mathbf{R}^{\mathbf{I}}_{\mathbf{target}}$", (6.6, 3.2))

    # place R_rel near the midpoint of source->target with a small
    # perpendicular offset so it sits just above the vector it labels
    mid = (source + target) / 2.0
    d = target - source
    d = d / np.linalg.norm(d)
    perp = np.array([-d[1], d[0]])          # left-hand normal
    r_rel_pos = mid + perp * 0.45
    draw_vector(source, target,
                r"$\mathbf{R}^{\mathbf{source}}_{\mathbf{rel}}$",
                tuple(r_rel_pos))

    # ------------------------------------------------------------------
    # Auxiliary blue construction (projection / sqrt(y^2 + z^2))
    # ------------------------------------------------------------------
    top = np.array([source[0] - 0.9, target[1] + 0.3])
    ax.plot([source[0], top[0]], [source[1], top[1]],
            "--", color=c_aux, lw=1.2)
    ax.plot([top[0], target[0]], [top[1], target[1]],
            "--", color=c_aux, lw=1.2)

    # sqrt label: upright, not rotated, offset to the left of the segment
    sqrt_anchor = (source + top) / 2.0
    ax.text(sqrt_anchor[0] - 0.75, sqrt_anchor[1],
            r"$\sqrt{y^2 + z^2}$", color=c_aux, fontsize=13,
            ha="center", va="center")   # no rotation -> upright

    # right-angle box at 'top', built from unit vectors along each
    # dashed segment so it actually sits in the corner where they meet
    u1 = (source - top); u1 /= np.linalg.norm(u1)   # toward source
    u2 = (target - top); u2 /= np.linalg.norm(u2)   # toward target
    s = 0.3                                          # box arm length
    p_a = top + u1 * s
    p_b = top + u2 * s
    p_c = top + (u1 + u2) * s                        # far corner of the box
    ax.plot([p_a[0], p_c[0]], [p_a[1], p_c[1]], color=c_aux, lw=1)
    ax.plot([p_b[0], p_c[0]], [p_b[1], p_c[1]], color=c_aux, lw=1)

    def angle_deg(vec):
        """Angle of a 2D vector in degrees, measured from +x axis."""
        return np.degrees(np.arctan2(vec[1], vec[0]))

    # ------------------------------------------------------------------
    # theta: between source +x axis and the source->target vector
    # ------------------------------------------------------------------
    x_axis_dir = np.array([1.0, 0.0])          # source x-hat direction (2D)
    to_target  = target - source

    a1 = angle_deg(x_axis_dir)                  # start at +x axis
    a2 = angle_deg(to_target)                   # sweep to the vector
    theta_r = 0.9                               # arc radius
    ax.add_patch(Arc(source, 2*theta_r, 2*theta_r,
                     angle=0, theta1=min(a1, a2), theta2=max(a1, a2),
                     color=c_aux, lw=1.3))

    # place the theta label at the mid-angle, just outside the arc
    mid = np.radians((a1 + a2) / 2.0)
    ax.text(source[0] + (theta_r + 0.25) * np.cos(mid),
            source[1] + (theta_r + 0.25) * np.sin(mid),
            r"$\theta$", color=c_aux, fontsize=14,
            ha="center", va="center")

    # ------------------------------------------------------------------
    # phi: between source +y axis and the dashed projection line (toward 'top')
    # ------------------------------------------------------------------
    y_axis_dir  = np.array([0.0, 1.0])          # source y-hat direction (2D)
    to_top      = top - source

    b1 = angle_deg(y_axis_dir)
    b2 = angle_deg(to_top)
    phi_r = 0.7
    ax.add_patch(Arc(source, 2*phi_r, 2*phi_r,
                     angle=0, theta1=min(b1, b2), theta2=max(b1, b2),
                     color=c_aux, lw=1.3))

    midb = np.radians((b1 + b2) / 2.0)
    ax.text(source[0] + (phi_r + 0.3) * np.cos(midb),
            source[1] + (phi_r + 0.3) * np.sin(midb),
            r"$\phi$", color=c_aux, fontsize=14,
            ha="center", va="center")

    ax.set_xlim(-0.5, 12)
    ax.set_ylim(-1, 8)
    fig.tight_layout()

Boresight
~~~~~~~~~

The Boresight model calculates the relative position of a target frame with respect to a source
frame, expressed in the source frame:

.. math::
    :label: relative-position
    :nowrap:

    \begin{equation}
        \mathbf{R_{rel}^{source}} = \mathbf{T_{source/I}}(\mathbf{R_{target}^I} - \mathbf{R_{source}^I})
    \end{equation}

The range between the source and target is straightforwardly:

.. math::
    :label: range
    :nowrap:

    \begin{equation}
        \rho_{rel} = \sqrt{x^2 + y^2 + z^2}
    \end{equation}

where :math:`\mathbf{R_{rel}^{source}} = \begin{bmatrix} x \\ y \\ z \end{bmatrix}_{source}`.

The sight angle between the source x-axis and the vector connecting the source and target origins
can be computed as:

.. math::
    :label: sight-angle
    :nowrap:

    \begin{equation}
        \theta = \tan^{-1}\left( \frac{\sqrt{y^2 + z^2}}{x} \right) = \sin^{-1}\left( \frac{\sqrt{y^2 + z^2}}{\rho_{rel}} \right) = \cos^{-1}\left( \frac{x}{\rho_{rel}} \right)
    \end{equation}

where :math:`\theta` is the sight angle.

The clock angle between the source y-axis and the projection of the vector connecting the source and
target origins onto the yz-plane can be computed as:

.. math::
    :label: clock-angle
    :nowrap:

    \begin{equation}
        \phi = \tan^{-1}\left( \frac{z}{y} \right) = \sin^{-1}\left( \frac{z}{\sqrt{y^2 + z^2}} \right) = \cos^{-1}\left( \frac{y}{\sqrt{y^2 + z^2}} \right)
    \end{equation}

where :math:`\phi` is the clock angle. The implementation of ``atan2`` will define output values
when either :math:`y = 0` or :math:`z = 0`.

To compute the rates of change:

.. math::
    :label: range-rate-cartesian
    :nowrap:

    \begin{equation}
        \dot{\rho}_{rel} = \frac{x\dot{x} + y\dot{y} + z\dot{z}}{\sqrt{x^2 + y^2 + z^2}}
    \end{equation}

Or, equivalently,

.. math::
    :label: range-rate
    :nowrap:

    \begin{equation}
         \dot{\rho}_{rel} = \mathbf{V_{rel}^{source}} \cdot \mathbf{u_{rel,\rho}^{source}}
    \end{equation}

where :math:`\mathbf{V_{rel}^{source}} \equiv \frac{d}{dt}\mathbf{R_{rel}^{source}}` is the relative
velocity vector of the target frame origin with respect to the source frame origin, and
:math:`\mathbf{u_{rel,\rho}^{source}} \equiv \frac{\mathbf{R_{rel}^{source}}}{||\mathbf{R_{rel}^{source}}||}`
is the unit vector pointing from the source frame origin to the target frame origin. Similarly,

.. math::
    :label: sight-angle-rate
    :nowrap:

    \begin{equation}
        \dot{\theta} = \mathbf{V_{rel}^{source}} \cdot \mathbf{u_{rel,\theta}^{source}} \rho_{rel}^{-1}
    \end{equation}

.. math::
    :label: clock-angle-rate
    :nowrap:

    \begin{equation}
        \dot{\phi} = \mathbf{V_{rel}^{source}} \cdot \mathbf{u_{rel,\phi}^{source}} \rho_{rel}^{-1}
    \end{equation}

where :math:`\mathbf{u_{rel,\theta}^{source}}` is the unit vector in the direction of increasing
:math:`\theta`, and :math:`\mathbf{u_{rel,\phi}^{source}}` is the unit vector in the direction of
increasing :math:`\phi`. Note that without the :math:`\rho_{rel}^{-1}` term, these values of
:math:`\dot{\theta}` and :math:`\dot{\phi}` would be in units of m s\ :sup:`−1`, so we must divide
them by :math:`\rho_{rel}` to convert to rad s\ :sup:`−1`.

.. math::
    :label: theta-unit-vector
    :nowrap:

    \begin{equation}
        \mathbf{u_{rel,\theta}^{source}} =
        \begin{bmatrix}
                -\sin{\theta} \\
                \cos{\phi}\cos{\theta} \\
                \sin{\phi}\cos{\theta}
        \end{bmatrix} =
        \begin{bmatrix}
                -\frac{\rho_{yz}}{\rho_{rel}} \\
                \frac{y}{\rho_{yz}} \frac{x}{\rho_{rel}} \\
                \frac{z}{\rho_{yz}} \frac{x}{\rho_{rel}}
        \end{bmatrix}
    \end{equation}

.. math::
    :label: phi-unit-vector
    :nowrap:

    \begin{equation}
        \mathbf{u_{rel,\phi}^{source}} =
        \begin{bmatrix}
                0 \\
                -\sin{\phi} \\
                \cos{\phi}
        \end{bmatrix} =
        \begin{bmatrix}
                0 \\
                \frac{-z}{\rho_{yz}} \\
                \frac{y}{\rho_{yz}}
        \end{bmatrix}
    \end{equation}

where :math:`x`, :math:`y`, :math:`z`, and their time derivatives are always that of the target
frame origin relative to the source frame, and where :math:`\rho_{yz} \equiv \sqrt{y^2 + z^2}`.

________________________________________________________

User’s Guide
============

Construction
------------

Include the model as shown below:

.. code-block:: cpp

    #include "cml/models/state_descriptors/boresight/include/boresight.hh"

There are two constructors you can use for this model. The default constructor takes no references.

.. code-block:: cpp

   Boresight boresight;

The custom constructor takes a reference to a string name that should be used for the
:cpp:member:`~cml::SubscriptionBase::subscribe_name` in :cpp:class:`cml::SubscriptionBase`.

.. code-block:: cpp

   Boresight boresight("Example Name");

Execution
---------

There are four methods to schedule for execution, to handle the model initialization, activation,
and model updates:

.. code-block:: cpp

   ("initialization") boresight.initialize(...);
   ("initialization") boresight.assign_indices(...)
   ("initialization") boresight.subscribe();
   (DYNAMICS, "scheduled") boresight.update();

The ``assign_indices()`` method is overloaded to support either 3-element arrays or 3
positional parameters of enumeration values. It may be called at any time in the
``"initialization"`` stage. Its variants are:

#. Each axis specified individually: :cpp:func:`void cml::Boresight::assign_indices(const AxisIndex, const AxisIndex, const AxisIndex)`
#. Axes specified as an array: :cpp:func:`void cml::Boresight::assign_indices(const AxisIndex (&)[3])`

The ``initialize()`` method is overloaded to support different combinations of
``jeod::RefFrame`` and ``jeod::DynBody``. Four variants are available:

#. With two reference frames: :cpp:func:`void cml::Boresight::initialize(const jeod::RefFrame&, const jeod::RefFrame&)`
#. With a source body, target frame, and source vehicle point name:
   :cpp:func:`void cml::Boresight::initialize(const jeod::DynBody&, const jeod::RefFrame&, const std::string&)`
#. With a source frame, target body, and source vehicle point name:
   :cpp:func:`void cml::Boresight::initialize(const jeod::RefFrame&, const jeod::DynBody&, const std::string&)`
#. With a source body, target body, source vehicle point name, and source vehicle point name:
   :cpp:func:`void cml::Boresight::initialize(const jeod::DynBody&, const jeod::DynBody&, const std::string&, const std::string&)`

If a ``jeod::RefFrame`` is not provided for the source and/or target, then a ``jeod::DynBody`` must be provided
with a known vehicle point name as the string. An empty string will be interpreted to mean the vehicle's
composite body.

.. important::

    ``Boresight::update()`` should be called after the target-frame and source-frame states have been
    updated. Otherwise, the relative state computed will be out of date.

Configuration
-------------

The model is disabled by default. To activate it, call the ``subscribe()`` method.

.. code-block:: cpp

   boresight.subscribe();

________________________________________________________

Verification and Validation
===========================

The Boresight model was unit-tested across a series of validation scenarios to ensure correct
handling of initialization, subscription, relative positioning, and sight-angle computation. A
total of 11 test runs were developed to cover all code paths, including edge cases for computations
and initialization, resulting in the code coverage as shown below.

Code Coverage
-------------

.. code-block:: text

    ------------------------------------------------------------------------------
                               GCC Code Coverage Report
    Directory: .
    ------------------------------------------------------------------------------
    File                                       Lines     Exec  Cover   Missing
    ------------------------------------------------------------------------------
    src/boresight.cc
                                                 144      139    96%   83,97,117,133,150
    ------------------------------------------------------------------------------
    TOTAL                                        144      139    96%
    ------------------------------------------------------------------------------

Exceptions
~~~~~~~~~~

The code coverage does not include the five lines that check whether the model is enabled or active in the
:cpp:class:`cml::SubscriptionBase`, as including these lines wouldn’t add much validation to the model and would
require modifying the base class attributes.

See detailed coverage information `here <https://coveralls.io/github/nasa/cml?branch=main>`_.


SIM_verif
---------

Unit Test Descriptions
~~~~~~~~~~~~~~~~~~~~~~

.. table:: Run Descriptions

    +----------------------------+---------------------------------------------------------------------+
    | **Run Group Name**         | **Description**                                                     |
    +============================+=====================================================================+
    | RUN_init_with_frames       | Boresight is initialized with 2 ``RefFrame``\ s                     |
    +----------------------------+---------------------------------------------------------------------+
    | RUN_init_with_source_point | Boresight is initialized with a ``RefFrame`` for the target and a   |
    |                            | ``DynBody`` and point name for the source                           |
    +----------------------------+---------------------------------------------------------------------+
    | RUN_init_with_target_point | Boresight is initialized with a ``DynBody`` and point name for the  |
    |                            | target and a ``RefFrame`` for the source                            |
    +----------------------------+---------------------------------------------------------------------+
    | RUN_init_with_empty_point  | Boresight is initialized with a ``RefFrame`` for the target and a   |
    |                            | ``DynBody`` and an empty point name for the source                  |
    +----------------------------+---------------------------------------------------------------------+
    | RUN_init_with_points       | Boresight is initialized with 2 ``DynBody``\ s and 2 point names    |
    +----------------------------+---------------------------------------------------------------------+
    | RUN_axis_aligned           | Target is aligned along source axis                                 |
    +----------------------------+---------------------------------------------------------------------+
    | RUN_tgt_velocity           | Target is placed at :math:`(2, 3, \sqrt{3})` and given a velocity   |
    |                            | of 1 m/s in the direction of one axis                               |
    +----------------------------+---------------------------------------------------------------------+
    | RUN_axis_indices           | Target is placed at :math:`(2, 3, \sqrt{3})`, and each valid        |
    |                            | permutation of axis_indices is given                                |
    +----------------------------+---------------------------------------------------------------------+
    | RUN_same_position          | Target is placed at the same position as the source and given a     |
    |                            | velocity of 1 m/s in the direction of one axis                      |
    +----------------------------+---------------------------------------------------------------------+

The unit tests includes 12 edge tests, 5 initialization tests with valid frame-point combinations,
and 2 negative tests for invalid setup. The validation focuses on checking correct calculation of
the relative range, sight angle, clock angle, and their rates of change, along with the correct
initialization option, based on varying source and target frame orientations. The previous table summarizes
each run and its configuration.

Test results confirm:

- Correct behavior for orthogonal and aligned positions.

- Stability when source and target frames coincide.

- Proper initialization, defaulting, and fatal error handling for different initialization options.

Initialization and Error Verification
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The Boresight model has four options to be initialized with, each of which has a run that tests it
by setting the appropriate init_option in the SIM_verif S_define. These runs log the init_option to
show which of the four options the model is initializing with. Beyond the verification of that
init_option, fake positions with higher-order magnitude numbers are included in the runs for either
the body state or the state of the mass point on the body to confirm the model is not using those
fake positions and is instead using the proper one. The following table shows the initialization
outputs and the relative position outputs to provide additional verification that the proper
positions are being used, which indicates that the reference frames the model is using were properly
initialized based on either the composite body position or the position of the mass point.

.. _tbl-init-options:

.. table:: Comparison of resulting and expected relative positions by init option.
    :class: data-table

    +--------------------------+----------------------------------+----------------------------------+
    |                          | **Resulting**                    | **Expected**                     |
    | **Run Name**             +-------------+--------------------+-------------+--------------------+
    |                          | init_option | Relative Position  | init_option | Relative Position  |
    +==========================+=============+====================+=============+====================+
    | RUN_init_with_frames     | 0           | 1, 2, 3            | 0           | [1,2,3]            |
    +--------------------------+-------------+--------------------+-------------+--------------------+
    | RUN_init_with            | 1           | 1, -2, -3          | 1           | [1,-2,-3]          |
    | _source_point            |             |                    |             |                    |
    +--------------------------+-------------+--------------------+-------------+--------------------+
    | RUN_init_with            | 2           | -1, -2, 3          | 2           | [-1,-2,3]          |
    | _target_point            |             |                    |             |                    |
    +--------------------------+-------------+--------------------+-------------+--------------------+
    | RUN_init_with            | 3           | 2, 2, 2            | 3           | [2,2,2]            |
    | _empty_point             |             |                    |             |                    |
    +--------------------------+-------------+--------------------+-------------+--------------------+
    | RUN_init_with_points     | 4           | 1, -2, 3           | 4           | [1,-2,3]           |
    +--------------------------+-------------+--------------------+-------------+--------------------+

As apart of this initialization, there’s a possibility that the specified vehicle point to locate
the *target-* or *source-frames* from could not exist. Run ``FAIL_init_with_bad_point`` tests this case
by initializing with a different vehicle point name, and as expected the model throws a CML failure
message terminating the run. Similarly, ``FAIL_invalid_initialize`` throws a ``TypeError`` because there is
no valid point to index.

Geometric Verification
~~~~~~~~~~~~~~~~~~~~~~

The following table shows sight angle outputs for key runs. Values are validated against analytical
expectations calculated from Equations :eq:`range`, :eq:`sight-angle`, :eq:`clock-angle`, :eq:`range-rate`,
:eq:`sight-angle-rate`, and :eq:`clock-angle-rate`.

.. _tbl-run-axis-aligned:

.. table:: ``RUN_axis_aligned`` results
   :class: data-table

   +------------------------+------------------------+------------------------+---------------------------+---------------------------+-----------------------------+---------------------------+---------------------------+-----------------------------+
   | **Input**                                                                | **Resulting**                                                                       | **Analytic**                                                                        |
   +------------------------+------------------------+------------------------+---------------------------+---------------------------+-----------------------------+---------------------------+---------------------------+-----------------------------+
   | :math:`\boldsymbol{x}` | :math:`\boldsymbol{y}` | :math:`\boldsymbol{z}` | :math:`\boldsymbol{\rho}` | :math:`\boldsymbol{\phi}` | :math:`\boldsymbol{\theta}` | :math:`\boldsymbol{\rho}` | :math:`\boldsymbol{\phi}` | :math:`\boldsymbol{\theta}` |
   +========================+========================+========================+===========================+===========================+=============================+===========================+===========================+=============================+
   | 1                      | 0                      | 0                      | 1                         | 0                         | 0                           | 1                         | 0                         | 0                           |
   +------------------------+------------------------+------------------------+---------------------------+---------------------------+-----------------------------+---------------------------+---------------------------+-----------------------------+
   | -1                     | 0                      | 0                      | 1                         | 0                         | 3.141592                    | 1                         | 0                         | :math:`\pi`                 |
   +------------------------+------------------------+------------------------+---------------------------+---------------------------+-----------------------------+---------------------------+---------------------------+-----------------------------+
   | 0                      | 1                      | 0                      | 1                         | 0                         | 1.570796                    | 1                         | 0                         | :math:`\pi/2`               |
   +------------------------+------------------------+------------------------+---------------------------+---------------------------+-----------------------------+---------------------------+---------------------------+-----------------------------+
   | 0                      | -1                     | 0                      | 1                         | 3.141592                  | 1.570796                    | 1                         | :math:`\pi`               | :math:`\pi/2`               |
   +------------------------+------------------------+------------------------+---------------------------+---------------------------+-----------------------------+---------------------------+---------------------------+-----------------------------+
   | 0                      | 0                      | 1                      | 1                         | 1.570796                  | 1.570796                    | 1                         | :math:`\pi/2`             | :math:`\pi/2`               |
   +------------------------+------------------------+------------------------+---------------------------+---------------------------+-----------------------------+---------------------------+---------------------------+-----------------------------+
   | 0                      | 0                      | -1                     | 1                         | -1.570796                 | 1.570796                    | 1                         | :math:`-\pi/2`            | :math:`\pi/2`               |
   +------------------------+------------------------+------------------------+---------------------------+---------------------------+-----------------------------+---------------------------+---------------------------+-----------------------------+

.. _tbl-run-tgt-velocity:

.. table:: ``RUN_tgt_velocity`` results. All have input :math:`(x, y, z) = (2, 3, \sqrt{3})` and output :math:`(\rho, \phi, \theta) = (4, 0.523599, 1.047198)`.
   :class: data-table

   +--------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   | **Input**                                                                                  | **Resulting**                                                                                         | **Analytic**                                                                                          |
   +------------------------------+------------------------------+------------------------------+---------------------------------+---------------------------------+-----------------------------------+---------------------------------+---------------------------------+-----------------------------------+
   | :math:`\boldsymbol{\dot{x}}` | :math:`\boldsymbol{\dot{y}}` | :math:`\boldsymbol{\dot{z}}` | :math:`\boldsymbol{\dot{\rho}}` | :math:`\boldsymbol{\dot{\phi}}` | :math:`\boldsymbol{\dot{\theta}}` | :math:`\boldsymbol{\dot{\rho}}` | :math:`\boldsymbol{\dot{\phi}}` | :math:`\boldsymbol{\dot{\theta}}` |
   +==============================+==============================+==============================+=================================+=================================+===================================+=================================+=================================+===================================+
   | 1                            | 0                            | 0                            | 0.5                             | 0                               | -0.216506                         | :math:`1/2`                     | :math:`0`                       | :math:`-\sqrt{3}/8`               |
   +------------------------------+------------------------------+------------------------------+---------------------------------+---------------------------------+-----------------------------------+---------------------------------+---------------------------------+-----------------------------------+
   | -1                           | 0                            | 0                            | -0.5                            | 0                               | 0.216506                          | :math:`-1/2`                    | :math:`0`                       | :math:`\sqrt{3}/8`                |
   +------------------------------+------------------------------+------------------------------+---------------------------------+---------------------------------+-----------------------------------+---------------------------------+---------------------------------+-----------------------------------+
   | 0                            | 1                            | 0                            | 0.75                            | -0.125                          | 0.108253                          | :math:`3/4`                     | :math:`-1/8`                    | :math:`\sqrt{3}/16`               |
   +------------------------------+------------------------------+------------------------------+---------------------------------+---------------------------------+-----------------------------------+---------------------------------+---------------------------------+-----------------------------------+
   | 0                            | -1                           | 0                            | -0.75                           | 0.125                           | -0.108253                         | :math:`-3/4`                    | :math:`1/8`                     | :math:`-\sqrt{3}/16`              |
   +------------------------------+------------------------------+------------------------------+---------------------------------+---------------------------------+-----------------------------------+---------------------------------+---------------------------------+-----------------------------------+
   | 0                            | 0                            | 1                            | 0.433013                        | 0.216506                        | 0.0625                            | :math:`\sqrt{3}/4`              | :math:`\sqrt{3}/8`              | :math:`1/16`                      |
   +------------------------------+------------------------------+------------------------------+---------------------------------+---------------------------------+-----------------------------------+---------------------------------+---------------------------------+-----------------------------------+
   | 0                            | 0                            | -1                           | -0.433013                       | -0.216506                       | -0.0625                           | :math:`-\sqrt{3}/4`             | :math:`-\sqrt{3}/8`             | :math:`-1/16`                     |
   +------------------------------+------------------------------+------------------------------+---------------------------------+---------------------------------+-----------------------------------+---------------------------------+---------------------------------+-----------------------------------+

.. _tbl-run-axis-indices:

.. table:: ``RUN_axis_indices`` results. All have input :math:`(x, y, z) = (2, 3, \sqrt{3})`.
   :class: data-table

   +--------------+-------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------+
   | **Input**    | **Resulting**                                                                       | **Analytic**                                                                                      |
   +--------------+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | Axes         | :math:`\boldsymbol{\rho}` | :math:`\boldsymbol{\phi}` | :math:`\boldsymbol{\theta}` | :math:`\boldsymbol{\rho}` | :math:`\boldsymbol{\phi}`         | :math:`\boldsymbol{\theta}`       |
   +====+====+====+===========================+===========================+=============================+===========================+===================================+===================================+
   | 1  | 2  | 3  | 4                         | 0.523599                  | 1.047198                    | 4                         | :math:`\arctan(\sqrt{3}/3)`       | :math:`\arctan(\sqrt{3})`         |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | 1  | 2  | -3 | 4                         | -0.523599                 | 1.047198                    | 4                         | :math:`\arctan(-\sqrt{3}/3)`      | :math:`\arctan(\sqrt{3})`         |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | 1  | -2 | 3  | 4                         | 2.617994                  | 1.047198                    | 4                         | :math:`\arctan(-\sqrt{3}/3)+\pi`  | :math:`\arctan(\sqrt{3})`         |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | 1  | -2 | -3 | 4                         | -2.617994                 | 1.047198                    | 4                         | :math:`\arctan(\sqrt{3}/3)-\pi`   | :math:`\arctan(\sqrt{3})`         |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | -1 | 2  | 3  | 4                         | 0.523599                  | 2.094395                    | 4                         | :math:`\arctan(\sqrt{3}/3)`       | :math:`\arctan(-\sqrt{3})+\pi`    |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | -1 | 2  | -3 | 4                         | -0.523599                 | 2.094395                    | 4                         | :math:`\arctan(-\sqrt{3}/3)`      | :math:`\arctan(-\sqrt{3})+\pi`    |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | -1 | -2 | 3  | 4                         | 2.617994                  | 2.094395                    | 4                         | :math:`\arctan(-\sqrt{3}/3)+\pi`  | :math:`\arctan(-\sqrt{3})+\pi`    |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | -1 | -2 | -3 | 4                         | -2.617994                 | 2.094395                    | 4                         | :math:`\arctan(\sqrt{3}/3)-\pi`   | :math:`\arctan(-\sqrt{3})+\pi`    |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | 2  | 3  | 1  | 4                         | 0.857072                  | 0.722734                    | 4                         | :math:`\arctan(2\sqrt{3}/3)`      | :math:`\arctan(\sqrt{7}/3)`       |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | 2  | 3  | -1 | 4                         | -0.857072                 | 0.722734                    | 4                         | :math:`\arctan(-2\sqrt{3}/3)`     | :math:`\arctan(\sqrt{7}/3)`       |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | 2  | -3 | 1  | 4                         | 2.284521                  | 0.722734                    | 4                         | :math:`\arctan(-2\sqrt{3}/3)+\pi` | :math:`\arctan(\sqrt{7}/3)`       |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | 2  | -3 | -1 | 4                         | -2.284521                 | 0.722734                    | 4                         | :math:`\arctan(2\sqrt{3}/3)-\pi`  | :math:`\arctan(\sqrt{7}/3)`       |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | -2 | 3  | 1  | 4                         | 0.857072                  | 2.418858                    | 4                         | :math:`\arctan(2\sqrt{3}/3)`      | :math:`\arctan(-\sqrt{7}/3)+\pi`  |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | -2 | 3  | -1 | 4                         | -0.857072                 | 2.418858                    | 4                         | :math:`\arctan(-2\sqrt{3}/3)`     | :math:`\arctan(-\sqrt{7}/3)+\pi`  |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | -2 | -3 | 1  | 4                         | 2.284521                  | 2.418858                    | 4                         | :math:`\arctan(-2\sqrt{3}/3)+\pi` | :math:`\arctan(-\sqrt{7}/3)+\pi`  |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | -2 | -3 | -1 | 4                         | -2.284521                 | 2.418858                    | 4                         | :math:`\arctan(2\sqrt{3}/3)-\pi`  | :math:`\arctan(-\sqrt{7}/3)+\pi`  |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | 3  | 1  | 2  | 4                         | 0.982794                  | 1.122964                    | 4                         | :math:`\arctan(3/2)`              | :math:`\arctan(\sqrt{13/3})`      |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | 3  | 1  | -2 | 4                         | -0.982794                 | 1.122964                    | 4                         | :math:`\arctan(-3/2)`             | :math:`\arctan(\sqrt{13/3})`      |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | 3  | -1 | 2  | 4                         | 2.158799                  | 1.122964                    | 4                         | :math:`\arctan(-3/2)+\pi`         | :math:`\arctan(\sqrt{13/3})`      |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | 3  | -1 | -2 | 4                         | -2.158799                 | 1.122964                    | 4                         | :math:`\arctan(3/2)-\pi`          | :math:`\arctan(\sqrt{13/3})`      |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | -3 | 1  | 2  | 4                         | 0.982794                  | 2.018629                    | 4                         | :math:`\arctan(3/2)`              | :math:`\arctan(-\sqrt{13/3})+\pi` |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | -3 | 1  | -2 | 4                         | -0.982794                 | 2.018629                    | 4                         | :math:`\arctan(-3/2)`             | :math:`\arctan(-\sqrt{13/3})+\pi` |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | -3 | -1 | 2  | 4                         | 2.158799                  | 2.018629                    | 4                         | :math:`\arctan(-3/2)+\pi`         | :math:`\arctan(-\sqrt{13/3})+\pi` |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | -3 | -1 | -2 | 4                         | -2.158799                 | 2.018629                    | 4                         | :math:`\arctan(3/2)-\pi`          | :math:`\arctan(-\sqrt{13/3})+\pi` |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | 1  | 3  | 2  | 4                         | 1.047198                  | 1.047198                    | 4                         | :math:`\arctan(\sqrt{3})`         | :math:`\arctan(\sqrt{3})`         |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | 1  | 3  | -2 | 4                         | -1.047198                 | 1.047198                    | 4                         | :math:`\arctan(-\sqrt{3})`        | :math:`\arctan(\sqrt{3})`         |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | 1  | -3 | 2  | 4                         | 2.094395                  | 1.047198                    | 4                         | :math:`\arctan(-\sqrt{3})+\pi`    | :math:`\arctan(\sqrt{3})`         |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | 1  | -3 | -2 | 4                         | -2.094395                 | 1.047198                    | 4                         | :math:`\arctan(\sqrt{3})-\pi`     | :math:`\arctan(\sqrt{3})`         |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | -1 | 3  | 2  | 4                         | 1.047198                  | 2.094395                    | 4                         | :math:`\arctan(\sqrt{3})`         | :math:`\arctan(-\sqrt{3})+\pi`    |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | -1 | 3  | -2 | 4                         | -1.047198                 | 2.094395                    | 4                         | :math:`\arctan(-\sqrt{3})`        | :math:`\arctan(-\sqrt{3})+\pi`    |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | -1 | -3 | 2  | 4                         | 2.094395                  | 2.094395                    | 4                         | :math:`\arctan(-\sqrt{3})+\pi`    | :math:`\arctan(-\sqrt{3})+\pi`    |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | -1 | -3 | -2 | 4                         | -2.094395                 | 2.094395                    | 4                         | :math:`\arctan(\sqrt{3})-\pi`     | :math:`\arctan(-\sqrt{3})+\pi`    |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | 2  | 1  | 3  | 4                         | 0.713724                  | 0.722734                    | 4                         | :math:`\arctan(\sqrt{3}/2)`       | :math:`\arctan(\sqrt{7}/3)`       |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | 2  | 1  | -3 | 4                         | -0.713724                 | 0.722734                    | 4                         | :math:`\arctan(-\sqrt{3}/2)`      | :math:`\arctan(\sqrt{7}/3)`       |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | 2  | -1 | 3  | 4                         | 2.427868                  | 0.722734                    | 4                         | :math:`\arctan(-\sqrt{3}/2)+\pi`  | :math:`\arctan(\sqrt{7}/3)`       |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | 2  | -1 | -3 | 4                         | -2.427868                 | 0.722734                    | 4                         | :math:`\arctan(\sqrt{3}/2)-\pi`   | :math:`\arctan(\sqrt{7}/3)`       |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | -2 | 1  | 3  | 4                         | 0.713724                  | 2.418858                    | 4                         | :math:`\arctan(\sqrt{3}/2)`       | :math:`\arctan(-\sqrt{7}/3)+\pi`  |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | -2 | 1  | -3 | 4                         | -0.713724                 | 2.418858                    | 4                         | :math:`\arctan(-\sqrt{3}/2)`      | :math:`\arctan(-\sqrt{7}/3)+\pi`  |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | -2 | -1 | 3  | 4                         | 2.427868                  | 2.418858                    | 4                         | :math:`\arctan(-\sqrt{3}/2)+\pi`  | :math:`\arctan(-\sqrt{7}/3)+\pi`  |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | -2 | -1 | -3 | 4                         | -2.427868                 | 2.418858                    | 4                         | :math:`\arctan(\sqrt{3}/2)-\pi`   | :math:`\arctan(-\sqrt{7}/3)+\pi`  |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | 3  | 2  | 1  | 4                         | 0.588003                  | 1.122964                    | 4                         | :math:`\arctan(2/3)`              | :math:`\arctan(\sqrt{13/3})`      |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | 3  | 2  | -1 | 4                         | -0.588003                 | 1.122964                    | 4                         | :math:`\arctan(-2/3)`             | :math:`\arctan(\sqrt{13/3})`      |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | 3  | -2 | 1  | 4                         | 2.553590                  | 1.122964                    | 4                         | :math:`\arctan(-2/3)+\pi`         | :math:`\arctan(\sqrt{13/3})`      |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | 3  | -2 | -1 | 4                         | -2.553590                 | 1.122964                    | 4                         | :math:`\arctan(2/3)-\pi`          | :math:`\arctan(\sqrt{13/3})`      |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | -3 | 2  | 1  | 4                         | 0.588003                  | 2.018629                    | 4                         | :math:`\arctan(2/3)`              | :math:`\arctan(-\sqrt{13/3})+\pi` |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | -3 | 2  | -1 | 4                         | -0.588003                 | 2.018629                    | 4                         | :math:`\arctan(-2/3)`             | :math:`\arctan(-\sqrt{13/3})+\pi` |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | -3 | -2 | 1  | 4                         | 2.553590                  | 2.018629                    | 4                         | :math:`\arctan(-2/3)+\pi`         | :math:`\arctan(-\sqrt{13/3})+\pi` |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+
   | -3 | -2 | -1 | 4                         | -2.553590                 | 2.018629                    | 4                         | :math:`\arctan(2/3)-\pi`          | :math:`\arctan(-\sqrt{13/3})+\pi` |
   +----+----+----+---------------------------+---------------------------+-----------------------------+---------------------------+-----------------------------------+-----------------------------------+

.. _tbl-run-same-position:

.. table:: ``RUN_same_position`` results. All have input :math:`(x, y, z) = (0, 0, 0)` and output :math:`(\rho, \phi, \theta) = (0, 0, 0)`. Note that "infinite" values are to be set to 0.
   :class: data-table

   +--------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   | **Input**                                                                                  | **Resulting**                                                                                         | **Analytic**                                                                                          |
   +------------------------------+------------------------------+------------------------------+---------------------------------+---------------------------------+-----------------------------------+---------------------------------+---------------------------------+-----------------------------------+
   | :math:`\boldsymbol{\dot{x}}` | :math:`\boldsymbol{\dot{y}}` | :math:`\boldsymbol{\dot{z}}` | :math:`\boldsymbol{\dot{\rho}}` | :math:`\boldsymbol{\dot{\phi}}` | :math:`\boldsymbol{\dot{\theta}}` | :math:`\boldsymbol{\dot{\rho}}` | :math:`\boldsymbol{\dot{\phi}}` | :math:`\boldsymbol{\dot{\theta}}` |
   +==============================+==============================+==============================+=================================+=================================+===================================+=================================+=================================+===================================+
   | 1                            | 0                            | 0                            | 1                               | 0                               | 0                                 | 1                               | 0                               | 0                                 |
   +------------------------------+------------------------------+------------------------------+---------------------------------+---------------------------------+-----------------------------------+---------------------------------+---------------------------------+-----------------------------------+
   | -1                           | 0                            | 0                            | -1                              | 0                               | 0                                 | -1                              | 0                               | 0                                 |
   +------------------------------+------------------------------+------------------------------+---------------------------------+---------------------------------+-----------------------------------+---------------------------------+---------------------------------+-----------------------------------+
   | 0                            | 1                            | 0                            | 0                               | 0                               | 0                                 | 0                               | 0                               | :math:`\infty`                    |
   +------------------------------+------------------------------+------------------------------+---------------------------------+---------------------------------+-----------------------------------+---------------------------------+---------------------------------+-----------------------------------+
   | 0                            | -1                           | 0                            | 0                               | 0                               | -0                                | 0                               | 0                               | :math:`-\infty`                   |
   +------------------------------+------------------------------+------------------------------+---------------------------------+---------------------------------+-----------------------------------+---------------------------------+---------------------------------+-----------------------------------+
   | 0                            | 0                            | 1                            | 0                               | 0                               | 0                                 | 0                               | :math:`\infty`                  | 0                                 |
   +------------------------------+------------------------------+------------------------------+---------------------------------+---------------------------------+-----------------------------------+---------------------------------+---------------------------------+-----------------------------------+
   | 0                            | 0                            | -1                           | 0                               | -0                              | 0                                 | 0                               | :math:`-\infty`                 | 0                                 |
   +------------------------------+------------------------------+------------------------------+---------------------------------+---------------------------------+-----------------------------------+---------------------------------+---------------------------------+-----------------------------------+
