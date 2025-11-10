/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   msg_err.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/29 16:22:14 by reriebsc          #+#    #+#             */
/*   Updated: 2025/06/29 16:29:56 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	not_valid_parm_number(void)
{
	printf("This is not a number of Parameter!\n");
	printf("Please enter 4 or 5 input Parameters!\n");
	printf("1) number of Philosophers\n");
	printf("2) time to die in milliseconds\n");
	printf("3) time to eat in milliseconds\n");
	printf("4) time to sleep in milliseconds\n");
	printf("5) optional number of times to eat\n");
}

void	not_vald_param_value(void)
{
	printf("You have put in not use valid parameter values!\n");
	printf("Number of Philos musst be > 1\n");
	printf("Only use positive values\n");
}
