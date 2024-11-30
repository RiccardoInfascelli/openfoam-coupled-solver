#ifndef COUPLING_H
#define COUPLING_H

/**
 * @brief Enum to define the coupling between the different fields.
 *        The fields are u,v,w for velocity, p for pressure and t for temperature.
 *        They should be used to define the coupling between the fields in the
 *        insertCoupling method.
 * 
 *        In the current implementation, it is sufficient to select just one component
 *        of the velocity field to define the coupling between the velocity and pressure 
 *        fields.
 * 
 *        Extend this enum class to include other fields.
 */
enum Coupling{u, v, w, p, t};

#endif